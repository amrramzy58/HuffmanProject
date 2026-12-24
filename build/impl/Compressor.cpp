// Compressor.cpp
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS         // lets Visual Studio accept sprintf / strcpy
#endif
#include "Compressor.h"
#include "ByteBuffer.h"
#include "FrequencyTable.h"
#include "HuffmanTree.h"
#include "BitIO.h"
#include "CodeFile.h"
#include "FileUtils.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

// ---------------------------------------------------------------------
// One Huffman round: in -> out. Fills info (codes, sizes, padding).
// ---------------------------------------------------------------------
static bool encodeRound(const ByteBuffer& in, ByteBuffer& out, RoundInfo* info, FrequencyTable& freq)
{
    freq.build(in.data(), in.size());

    HuffmanTree tree;
    if (!tree.buildFromFrequencies(freq))
        return false;
    tree.generateCodes(info->codes);

    out.clear();
    out.reserve(in.size() / 2 + 16);
    BitWriter writer(out);
    const char* data = in.data();
    for (long i = 0; i < in.size(); i++)
    {
        int symbol = (unsigned char)data[i];
        writer.writeCode(info->codes.get(symbol), info->codes.length(symbol));
    }

    info->paddingBits = writer.flush();
    info->inputSize = in.size();
    info->outputSize = out.size();
    return true;
}

// ---------------------------------------------------------------------
// Undo one round: rebuild the tree from the saved codes and read the bits:
// 0 = go left, 1 = go right, reaching a leaf = one original byte.
// ---------------------------------------------------------------------
static bool decodeRound(const ByteBuffer& in, ByteBuffer& out, const RoundInfo* info, char* error)
{
    if (in.size() != info->outputSize)
    {
        strcpy(error, "compressed data size does not match the .cod file");
        return false;
    }

    HuffmanTree tree;
    if (!tree.buildFromCodes(info->codes))
    {
        strcpy(error, "the code table in the .cod file is not a valid Huffman code");
        return false;
    }

    out.clear();
    out.reserve(info->inputSize + 1);
    BitReader reader(in.data(), in.size());
    const HuffmanNode* root = tree.getRoot();

    for (long produced = 0; produced < info->inputSize; produced++)
    {
        const HuffmanNode* node = root;
        while (!node->leaf)
        {
            int bit = reader.readBit();
            if (bit < 0)
            {
                strcpy(error, "compressed data ended too early");
                return false;
            }
            node = (bit == 0) ? node->left : node->right;
            if (node == NULL)
            {
                strcpy(error, "invalid bit sequence in the compressed data");
                return false;
            }
        }
        out.append((char)node->symbol);
    }

    // what is left must be exactly the padding bits
    if (reader.bitsLeft() != info->paddingBits)
    {
        strcpy(error, "padding mismatch, the .com and .cod files do not belong together");
        return false;
    }
    return true;
}

static double percent(long part, long whole)
{
    if (whole == 0)
        return 0.0;
    return 100.0 * (double)part / (double)whole;
}

static double secondsSince(clock_t start)
{
    return (double)(clock() - start) / CLOCKS_PER_SEC;
}

// ---------------------------------------------------------------------
// Compress
// ---------------------------------------------------------------------
bool compressFile(const char* inputPath, bool verbose)
{
    clock_t start = clock();
    if (strlen(inputPath) >= MAX_PATH_LEN)
    {
        printf("Error: the path is too long\n");
        return false;
    }

    ByteBuffer current;
    if (!readFile(inputPath, current))
    {
        printf("Error: cannot read the file \"%s\"\n", inputPath);
        return false;
    }

    char comPath[MAX_PATH_LEN + 8];
    char codPath[MAX_PATH_LEN + 8];
    sprintf(comPath, "%s.com", inputPath);
    sprintf(codPath, "%s.cod", inputPath);

    CodFileData* cod = new CodFileData();       // big struct -> keep it in the heap
    getFileName(inputPath, cod->originalName);
    cod->originalSize = current.size();
    cod->rounds = 0;

    printf("Compressing \"%s\" (%ld bytes)\n", inputPath, current.size());

    if (current.size() == 0)
    {
        printf("  The file is empty: nothing to encode, writing an empty .com file.\n");
    }
    else
    {
        ByteBuffer next;
        RoundInfo* trial = new RoundInfo();
        FrequencyTable freq;

        // Bonus: automatic recursive compression, up to MAX_ROUNDS rounds.
        for (int r = 0; r < MAX_ROUNDS; r++)
        {
            if (!encodeRound(current, next, trial, freq))
                break;

            if (r == 0 && verbose)
            {
                printf("\nFrequency table and Huffman codes:\n");
                freq.print(&trial->codes);
                printf("\n");
            }

            // Every round also adds its code table to the .cod file, so a round
            // is worth keeping only if it saves more bytes than its table costs.
            long tableCost = roundSize(r + 1, trial);
            bool smaller = next.size() + tableCost < current.size();

            printf("  Round %d: %ld -> %ld bytes (%d symbols, code table %ld bytes)",
                   r + 1, current.size(), next.size(), freq.uniqueCount(), tableCost);

            // Round 1 is always kept. The next rounds only if the total gets smaller.
            if (r > 0 && !smaller)
            {
                printf("  -> no gain, stopping\n");
                break;
            }
            printf("  -> kept\n");

            cod->round[r] = *trial;
            cod->rounds = r + 1;
            current.swap(next);                 // the output of this round is the input of the next
        }
        delete trial;
    }

    bool ok = writeFile(comPath, current.data(), current.size()) &&
              writeCodeFile(codPath, cod);
    if (!ok)
    {
        printf("Error: cannot write the output files next to the input file\n");
        delete cod;
        return false;
    }

    printf("\nDone in %.2f s\n", secondsSince(start));
    printf("  Original : %ld bytes\n", cod->originalSize);
    printf("  .com     : %ld bytes (%.2f%% of the original)  %s\n",
           current.size(), percent(current.size(), cod->originalSize), comPath);
    printf("  .cod     : %ld bytes  %s\n", fileSize(codPath), codPath);
    printf("  Rounds   : %d\n", cod->rounds);

    delete cod;
    return true;
}

// ---------------------------------------------------------------------
// Decompress
// ---------------------------------------------------------------------
bool decompressFile(const char* path)
{
    clock_t start = clock();

    if (strlen(path) >= MAX_PATH_LEN)
    {
        printf("Error: the path is too long\n");
        return false;
    }

    // accept "doc.txt.com", "doc.txt.cod" or just "doc.txt"
    char base[MAX_PATH_LEN + 8];
    strcpy(base, path);
    if (endsWith(base, ".com") || endsWith(base, ".cod"))
        base[strlen(base) - 4] = '\0';

    char comPath[MAX_PATH_LEN + 8];
    char codPath[MAX_PATH_LEN + 8];
    sprintf(comPath, "%s.com", base);
    sprintf(codPath, "%s.cod", base);

    if (!fileExists(comPath))
    {
        printf("Error: compressed file not found: %s\n", comPath);
        return false;
    }
    if (!fileExists(codPath))
    {
        printf("Error: code file not found: %s\n", codPath);
        return false;
    }

    CodFileData* cod = new CodFileData();
    char error[400];
    if (!readCodeFile(codPath, cod, error))
    {
        printf("Error: %s\n", error);
        delete cod;
        return false;
    }

    ByteBuffer current, next;
    if (!readFile(comPath, current))
    {
        printf("Error: cannot read %s\n", comPath);
        delete cod;
        return false;
    }

    printf("Decompressing \"%s\" (%d round(s))\n", comPath, cod->rounds);

    // undo the rounds in reverse order: the last round first
    for (int r = cod->rounds - 1; r >= 0; r--)
    {
        if (!decodeRound(current, next, &cod->round[r], error))
        {
            printf("Error in round %d: %s\n", r + 1, error);
            delete cod;
            return false;
        }
        printf("  Undo round %d: %ld -> %ld bytes\n", r + 1, current.size(), next.size());
        current.swap(next);
    }

    if (current.size() != cod->originalSize)
    {
        printf("Error: decoded size %ld does not match the original size %ld\n",
               current.size(), cod->originalSize);
        delete cod;
        return false;
    }

    // restore the original file name in the folder of the .com file
    char outPath[2 * MAX_PATH_LEN + 8];
    getDirectory(comPath, outPath);
    strcat(outPath, cod->originalName);

    if (fileExists(outPath))
        printf("  Note: overwriting the existing file %s\n", outPath);

    if (!writeFile(outPath, current.data(), current.size()))
    {
        printf("Error: cannot write %s\n", outPath);
        delete cod;
        return false;
    }

    printf("\nDone in %.2f s\n", secondsSince(start));
    printf("  Restored : %s (%ld bytes)\n", outPath, current.size());
    delete cod;
    return true;
}

// ---------------------------------------------------------------------
// Show the frequency table and the codes only
// ---------------------------------------------------------------------
bool showTable(const char* inputPath)
{
    ByteBuffer data;
    if (!readFile(inputPath, data))
    {
        printf("Error: cannot read the file \"%s\"\n", inputPath);
        return false;
    }
    if (data.size() == 0)
    {
        printf("The file is empty: the frequency table has no entries.\n");
        return true;
    }

    FrequencyTable freq;
    freq.build(data.data(), data.size());
    HuffmanTree tree;
    tree.buildFromFrequencies(freq);
    CodeTable* codes = new CodeTable();
    tree.generateCodes(*codes);

    double bits = 0;
    for (int s = 0; s < SYMBOL_COUNT; s++)
        bits += (double)freq.get(s) * codes->length(s);

    printf("Frequency table and Huffman codes for \"%s\":\n", inputPath);
    freq.print(codes);
    printf("  Encoded size: %.0f bits = %.0f bytes, average %.3f bits/symbol\n",
           bits, (double)(long)((bits + 7) / 8), bits / (double)data.size());
    delete codes;
    return true;
}

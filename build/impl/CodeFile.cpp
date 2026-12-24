// CodeFile.cpp
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS         // lets Visual Studio accept fopen / fscanf / sprintf
#endif
#include "CodeFile.h"
#include <string.h>

static const char* MAGIC = "HUFFMAN-COD";
static const int   VERSION = 1;

// Writes one line to the file (if out is not NULL) and returns its length.
static long putLine(FILE* out, const char* line)
{
    if (out != NULL)
        fputs(line, out);
    return (long)strlen(line);
}

// Writes a whole round (or only measures it when out is NULL). Returns its size in bytes.
static long writeRound(FILE* out, int number, const RoundInfo* info)
{
    char line[MAX_CODE_LENGTH + 32];
    long total = 0;

    sprintf(line, "ROUND %d\n", number);                    total += putLine(out, line);
    sprintf(line, "INPUT_SIZE %ld\n", info->inputSize);     total += putLine(out, line);
    sprintf(line, "OUTPUT_SIZE %ld\n", info->outputSize);   total += putLine(out, line);
    sprintf(line, "PADDING %d\n", info->paddingBits);       total += putLine(out, line);
    sprintf(line, "SYMBOLS %d\n", info->codes.symbolCount()); total += putLine(out, line);

    for (int s = 0; s < SYMBOL_COUNT; s++)
    {
        if (info->codes.has(s))
        {
            sprintf(line, "%d %s\n", s, info->codes.get(s));
            total += putLine(out, line);
        }
    }
    total += putLine(out, "END_ROUND\n");
    return total;
}

long roundSize(int number, const RoundInfo* info)
{
    return writeRound(NULL, number, info);
}

bool writeCodeFile(const char* path, const CodFileData* data)
{
    FILE* out = fopen(path, "wb");
    if (out == NULL)
        return false;

    fprintf(out, "%s %d\n", MAGIC, VERSION);
    fprintf(out, "NAME %s\n", data->originalName);
    fprintf(out, "ORIGINAL_SIZE %ld\n", data->originalSize);
    fprintf(out, "ROUNDS %d\n", data->rounds);

    for (int r = 0; r < data->rounds; r++)
        writeRound(out, r + 1, &data->round[r]);

    bool ok = (ferror(out) == 0);
    fclose(out);
    return ok;
}

// reads "KEY value" and checks that the key is the expected one
static bool expectKey(FILE* in, const char* key, long* value)
{
    char word[64];
    if (fscanf(in, " %63s", word) != 1 || strcmp(word, key) != 0)
        return false;
    return fscanf(in, "%ld", value) == 1;
}

bool readCodeFile(const char* path, CodFileData* data, char* error)
{
    FILE* in = fopen(path, "rb");
    if (in == NULL)
    {
        sprintf(error, "cannot open code file: %s", path);
        return false;
    }

    char word[64];
    long value = 0;

    if (fscanf(in, " %63s", word) != 1 || strcmp(word, MAGIC) != 0 ||
        fscanf(in, "%ld", &value) != 1 || value != VERSION)
    {
        strcpy(error, "not a valid .cod file (bad header)");
        fclose(in);
        return false;
    }

    // NAME takes the rest of the line, so file names with spaces work
    if (fscanf(in, " %63s", word) != 1 || strcmp(word, "NAME") != 0)
    {
        strcpy(error, "missing NAME");
        fclose(in);
        return false;
    }
    fgetc(in);                                          // the single space after NAME
    if (fgets(data->originalName, MAX_PATH_LEN, in) == NULL)
    {
        strcpy(error, "empty original file name");
        fclose(in);
        return false;
    }
    int len = (int)strlen(data->originalName);
    while (len > 0 && (data->originalName[len - 1] == '\n' || data->originalName[len - 1] == '\r'))
        data->originalName[--len] = '\0';
    if (len == 0)
    {
        strcpy(error, "empty original file name");
        fclose(in);
        return false;
    }

    if (!expectKey(in, "ORIGINAL_SIZE", &data->originalSize) || data->originalSize < 0)
    {
        strcpy(error, "missing ORIGINAL_SIZE");
        fclose(in);
        return false;
    }

    if (!expectKey(in, "ROUNDS", &value) || value < 0 || value > MAX_ROUNDS)
    {
        strcpy(error, "invalid ROUNDS");
        fclose(in);
        return false;
    }
    data->rounds = (int)value;

    for (int r = 0; r < data->rounds; r++)
    {
        RoundInfo* info = &data->round[r];
        info->codes.clear();

        if (!expectKey(in, "ROUND", &value) || value != r + 1)
        {
            strcpy(error, "rounds out of order");
            fclose(in);
            return false;
        }
        if (!expectKey(in, "INPUT_SIZE", &info->inputSize) ||
            !expectKey(in, "OUTPUT_SIZE", &info->outputSize))
        {
            strcpy(error, "missing round sizes");
            fclose(in);
            return false;
        }
        if (!expectKey(in, "PADDING", &value) || value < 0 || value > 7)
        {
            strcpy(error, "invalid PADDING");
            fclose(in);
            return false;
        }
        info->paddingBits = (int)value;

        long symbols = 0;
        if (!expectKey(in, "SYMBOLS", &symbols) || symbols < 1 || symbols > SYMBOL_COUNT)
        {
            strcpy(error, "invalid SYMBOLS");
            fclose(in);
            return false;
        }

        for (long i = 0; i < symbols; i++)
        {
            int sym = 0;
            char bits[MAX_CODE_LENGTH + 8];
            if (fscanf(in, "%d %263s", &sym, bits) != 2 || sym < 0 || sym > 255)
            {
                strcpy(error, "bad code line");
                fclose(in);
                return false;
            }
            if (info->codes.has(sym) || !info->codes.set(sym, bits))
            {
                strcpy(error, "invalid or duplicate code");
                fclose(in);
                return false;
            }
        }

        if (fscanf(in, " %63s", word) != 1 || strcmp(word, "END_ROUND") != 0)
        {
            strcpy(error, "missing END_ROUND");
            fclose(in);
            return false;
        }
    }

    fclose(in);
    return true;
}

// Reads and writes the .cod file. It is a plain text file with everything needed
// to decompress the .com file later:
//   HUFFMAN-COD 1
//   NAME document.txt          <- original file name (restored when decompressing)
//   ORIGINAL_SIZE 1520
//   ROUNDS 2                   <- number of compression rounds that were kept
//   ROUND 1
//   INPUT_SIZE 1520            <- bytes before this round
//   OUTPUT_SIZE 870            <- bytes after this round
//   PADDING 3                  <- zero bits added to fill the last byte
//   SYMBOLS 41
//   32 110                     <- byte value, Huffman code
//   101 0100
//   END_ROUND
//   ROUND 2

#pragma once
#include <stdio.h>
#include "CodeTable.h"
#include "FileUtils.h"

const int MAX_ROUNDS = 5;

struct RoundInfo
{
    long      inputSize;
    long      outputSize;
    int       paddingBits;
    CodeTable codes;

    RoundInfo()
    {
        inputSize = 0;
        outputSize = 0;
        paddingBits = 0;
    }
};

struct CodFileData
{
    char      originalName[MAX_PATH_LEN];
    long      originalSize;
    int       rounds;
    // Only the first rounds entries describe saved compression rounds.
    RoundInfo round[MAX_ROUNDS];

    CodFileData()
    {
        originalName[0] = '\0';
        originalSize = 0;
        rounds = 0;
    }
};

bool writeCodeFile(const char* path, const CodFileData* data);
long roundSize(int number, const RoundInfo* info);     // bytes this round adds to the .cod file
// error is a caller-provided diagnostic buffer.
bool readCodeFile(const char* path, CodFileData* data, char* error);

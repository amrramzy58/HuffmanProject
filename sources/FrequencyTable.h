// FrequencyTable.h
// Counts how many times each byte value (0..255) appears in the input.
#pragma once
#include <stdio.h>
#include "CodeTable.h"

class FrequencyTable
{
public:
    FrequencyTable(); //constructor

    void clear(); //bsfr el 3dad
    void build(const char* data, long size);        // one pass over the data

    long get(int symbol) const { return counts[symbol]; }
    int  uniqueCount() const;
    long total() const;

    // Prints the table sorted by frequency (highest first). If codes is given,
    // the Huffman code of each symbol is printed too.
    void print(const CodeTable* codes = NULL) const;

    // Readable form of a byte: 'A', SPACE, \n, 0x1F ...
    static void describeSymbol(int symbol, char* out);

private:
    long counts[SYMBOL_COUNT];
};

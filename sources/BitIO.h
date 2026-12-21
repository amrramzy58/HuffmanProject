// BitIO.h
// BitWriter packs single bits into bytes (first bit goes to the left side of the byte).
// BitReader reads them back one by one.
#pragma once
#include "ByteBuffer.h"

class BitWriter
{
public:
    BitWriter(ByteBuffer& output);

    void writeBit(int bit);
    void writeCode(const char* bits, int length);   // bits is a '0' / '1' string

    // Writes the last incomplete byte, filling the unused bits with 0.
    // Returns how many padding bits were added (0..7).
    int flush();

private:
    ByteBuffer& out;
    int         current;        // bits collected so far
    int         bitsInCurrent;  // how many bits are in current
};

class BitReader
{
public:
    BitReader(const char* data, long size);

    int readBit();              // 0 or 1, or -1 when there are no bits left
    int bitsLeft() const;

private:
    const char* data;
    long        size;
    long        bytePos;        // byte we are reading
    int         bitPos;         // bit inside this byte (0 = leftmost)
};

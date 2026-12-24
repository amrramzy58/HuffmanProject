// BitIO.cpp
#include "BitIO.h"

BitWriter::BitWriter(ByteBuffer& output) : out(output)
{
    current = 0;
    bitsInCurrent = 0;
}

void BitWriter::writeBit(int bit)
{
    current = current * 2 + bit;        // push the bit on the right
    bitsInCurrent++;
    if (bitsInCurrent == 8)             // full byte -> store it
    {
        out.append((char)current);
        current = 0;
        bitsInCurrent = 0;
    }
}

void BitWriter::writeCode(const char* bits, int length)
{
    for (int i = 0; i < length; i++)
        writeBit(bits[i] == '1' ? 1 : 0);
}

int BitWriter::flush()
{
    if (bitsInCurrent == 0)
        return 0;

    int padding = 8 - bitsInCurrent;
    current = current << padding;       // the padding bits are zeros
    out.append((char)current);
    current = 0;
    bitsInCurrent = 0;
    return padding;
}

BitReader::BitReader(const char* d, long s)
{
    data = d;
    size = s;
    bytePos = 0;
    bitPos = 0;
}

int BitReader::readBit()
{
    if (bytePos >= size)
        return -1;

    int bit = ((unsigned char)data[bytePos] >> (7 - bitPos)) & 1;
    bitPos++;
    if (bitPos == 8)
    {
        bitPos = 0;
        bytePos++;
    }
    return bit;
}

int BitReader::bitsLeft() const
{
    long bytesLeft = size - bytePos;
    if (bytesLeft > 1)
        return 9;                       // more than 8: the exact number does not matter
    if (bytesLeft == 0)
        return 0;
    return 8 - bitPos;                  // exactly one byte left
}

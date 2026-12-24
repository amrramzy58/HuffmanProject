// ByteBuffer.cpp
#include "ByteBuffer.h"
#include <stdio.h>      // for NULL

ByteBuffer::ByteBuffer()
{
    buffer = NULL;
    length = 0;
    capacity = 0;
}

ByteBuffer::~ByteBuffer()
{
    delete[] buffer;
}

void ByteBuffer::reserve(long newCapacity)
{
    if (newCapacity <= capacity)
        return;

    char* bigger = new char[newCapacity];
    for (long i = 0; i < length; i++)
        bigger[i] = buffer[i];

    delete[] buffer;
    buffer = bigger;
    capacity = newCapacity;
}

void ByteBuffer::append(char value)
{
    if (length == capacity)
        reserve(capacity < 64 ? 64 : capacity * 2);     // double the size when full
    buffer[length] = value;
    length++;
}

void ByteBuffer::clear()
{
    length = 0;
}

void ByteBuffer::swap(ByteBuffer& other)
{
    char* tb = buffer;   buffer = other.buffer;     other.buffer = tb;
    long  tl = length;   length = other.length;     other.length = tl;
    long  tc = capacity; capacity = other.capacity; other.capacity = tc;
}

//our growable byte array that doubles in size when full. It holds the file data and each round's output.
#pragma once

class ByteBuffer
{
public:
    ByteBuffer();
    ~ByteBuffer();

    void append(char value);               //add one byte at the end
    void reserve(long newCapacity);
    void clear();
    void swap(ByteBuffer& other);          //exchange the contents of two buffers

    char* data()
    {
        return buffer; 
    }
    const char* data() const 
    {
        return buffer; 
    }
    long size() const 
    { 
        return length;
    }

private:
    char* buffer;
    long  length;
    long  capacity;

    ByteBuffer(const ByteBuffer&);
    ByteBuffer& operator=(const ByteBuffer&);
};

// FileUtils.cpp
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS         // lets Visual Studio accept fopen / strcpy
#endif
#include "FileUtils.h"
#include <stdio.h>
#include <string.h>

bool readFile(const char* path, ByteBuffer& out)
{
    FILE* f = fopen(path, "rb");        // "rb" = binary mode, works for any file type
    if (f == NULL)
        return false;

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (size < 0)
    {
        fclose(f);
        return false;
    }

    out.clear();
    out.reserve(size + 1);

    char chunk[65536];                  // read 64 KB at a time
    long remaining = size;
    while (remaining > 0)
    {
        long want = remaining < 65536 ? remaining : 65536;
        long got = (long)fread(chunk, 1, want, f);
        if (got <= 0)
        {
            fclose(f);
            return false;
        }
        for (long i = 0; i < got; i++)
            out.append(chunk[i]);
        remaining -= got;
    }

    fclose(f);
    return true;
}

bool writeFile(const char* path, const char* data, long size)
{
    FILE* f = fopen(path, "wb");
    if (f == NULL)
        return false;

    bool ok = true;
    if (size > 0)
        ok = (long)fwrite(data, 1, size, f) == size;
    fclose(f);
    return ok;
}

bool fileExists(const char* path)
{
    FILE* f = fopen(path, "rb");
    if (f == NULL)
        return false;
    fclose(f);
    return true;
}

long fileSize(const char* path)
{
    FILE* f = fopen(path, "rb");
    if (f == NULL)
        return -1;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fclose(f);
    return size;
}

// position of the last '\' or '/' in the path, -1 if there is none
static int lastSeparator(const char* path)
{
    int pos = -1;
    for (int i = 0; path[i] != '\0'; i++)
        if (path[i] == '\\' || path[i] == '/')
            pos = i;
    return pos;
}

void getFileName(const char* path, char* out)
{
    strcpy(out, path + lastSeparator(path) + 1);
}

void getDirectory(const char* path, char* out)
{
    int pos = lastSeparator(path);
    for (int i = 0; i <= pos; i++)
        out[i] = path[i];
    out[pos + 1] = '\0';
}

bool endsWith(const char* text, const char* ending)
{
    int a = (int)strlen(text);
    int b = (int)strlen(ending);
    if (b > a)
        return false;

    for (int i = 0; i < b; i++)
    {
        char x = text[a - b + i];
        char y = ending[i];
        if (x >= 'A' && x <= 'Z') x = (char)(x - 'A' + 'a');
        if (y >= 'A' && y <= 'Z') y = (char)(y - 'A' + 'a');
        if (x != y)
            return false;
    }
    return true;
}

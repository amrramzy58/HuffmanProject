// FileUtils.h
// Reading / writing files in binary mode and small helpers for file names.
// Paths are plain char arrays (both '\' and '/' are accepted).
#pragma once
#include "ByteBuffer.h"

const int MAX_PATH_LEN = 1000;          // size of the char arrays that hold a path

bool readFile(const char* path, ByteBuffer& out);
bool writeFile(const char* path, const char* data, long size);
bool fileExists(const char* path);
long fileSize(const char* path);        // -1 if the file does not exist

void getFileName(const char* path, char* out);      // "C:\a\doc.txt" -> "doc.txt"
void getDirectory(const char* path, char* out);     // "C:\a\doc.txt" -> "C:\a\"
bool endsWith(const char* text, const char* ending);        // ignores upper / lower case

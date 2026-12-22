// Compressor.h
// The main operations used by main():
//   compressFile   : input -> input.com + input.cod (with automatic extra rounds)
//   decompressFile : name.com + name.cod -> the original file (same folder, original name)
//   showTable      : prints the frequency table and the Huffman codes of a file
#pragma once

bool compressFile(const char* inputPath, bool verbose);
bool decompressFile(const char* path);
bool showTable(const char* inputPath);

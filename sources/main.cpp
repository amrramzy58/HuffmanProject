// main.cpp
//   HuffmanCompressor.exe -c <file>          compress  -> file.com + file.cod
//   HuffmanCompressor.exe -c <file> -v       compress and print the frequency table + codes
//   HuffmanCompressor.exe -d <file.com>      decompress -> the original file, same folder
//   HuffmanCompressor.exe -t <file>          only show the frequency table and the codes
//   HuffmanCompressor.exe                    menu
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS         // lets Visual Studio accept scanf / strcmp
#endif
#include <stdio.h>
#include <string.h>
#include "Compressor.h"
#include "FileUtils.h"

/*File Select Includes*/
#include "FilePicker.h"    
/* End of File Select Includes*/

static void printUsage(const char* program)
{
    printf("Huffman File Compressor - ECE2103 Data Structures & Algorithms\n\n");
    printf("Usage:\n");
    printf("  %s -c <file> [-v]   Compress (creates <file>.com and <file>.cod)\n", program);
    printf("  %s -d <file.com>    Decompress (restores the original file)\n", program);
    printf("  %s -t <file>        Show the frequency table and the Huffman codes\n", program);
    printf("  %s                  Menu\n\n", program);
    printf("Options:\n");
    printf("  -v   verbose: print the frequency table and the codes while compressing\n");
}

// removes quotes and spaces around a path (drag & drop adds quotes)
static void cleanPath(char* p)
{
    int len = (int)strlen(p);
    while (len > 0 && (p[len - 1] == '"' || p[len - 1] == ' ' || p[len - 1] == '\r' || p[len - 1] == '\n'))
        p[--len] = '\0';

    int start = 0;
    while (p[start] == '"' || p[start] == ' ')
        start++;
    if (start > 0)
        memmove(p, p + start, strlen(p + start) + 1);
}

static int menu()
{
    while (true)
    {
        printf("\n========================================\n");
        printf("   Huffman File Compressor (ECE2103)\n");
        printf("========================================\n");
        printf("  1. Compress a file\n");
        printf("  2. Decompress a .com file\n");
        printf("  3. Show the frequency table and the codes\n");
        printf("  4. Exit\n");
        printf("Choose: ");

        char ch;
        if (scanf(" %c", &ch) != 1)
            return 0;

        if (ch == '4')
            return 0;

        if (ch != '1' && ch != '2' && ch != '3')
        {
            printf("Wrong choice !\n");
            continue;
        }

        char path[MAX_PATH_LEN];
        /*File Select Update*/
        printf("\nHow do you want to give the file?\n");
        printf("  1. Pick it in a window\n");
        printf("  2. Copy / type the path\n");
        printf("Choose: ");

        char how;
        if (scanf(" %c", &how) != 1)
            return 0;

        if (how == '1')
        {
            if (!pickFile(path, MAX_PATH_LEN, ch == '2'))
            {
                printf("No file was chosen.\n");
                continue;
            }
        }
        else if (how == '2')
        {
            printf("Enter the file path: ");
            if (scanf(" %999[^\n]", path) != 1)
                return 0;
        }
        else
        {
            printf("Wrong choice !\n");
            continue;
        }
        /* End of File Select Update*/
        cleanPath(path);

        if (ch == '1')
            compressFile(path, false);
        else if (ch == '2')
            decompressFile(path);
        else
            showTable(path);
    }
}

int main(int argc, char* argv[])
{
    if (argc == 1)
        return menu();

    const char* command = argv[1];

    if (strcmp(command, "-h") == 0 || strcmp(command, "--help") == 0 || strcmp(command, "/?") == 0)
    {
        printUsage(argv[0]);
        return 0;
    }

    if (argc < 3)
    {
        printf("Error: missing file name.\n\n");
        printUsage(argv[0]);
        return 1;
    }

    char file[MAX_PATH_LEN];
    if (strlen(argv[2]) >= MAX_PATH_LEN - 10)
    {
        printf("Error: the path is too long.\n");
        return 1;
    }
    strcpy(file, argv[2]);
    cleanPath(file);

    bool verbose = (argc >= 4 && strcmp(argv[3], "-v") == 0);

    bool ok;
    if (strcmp(command, "-c") == 0)
        ok = compressFile(file, verbose);
    else if (strcmp(command, "-d") == 0)
        ok = decompressFile(file);
    else if (strcmp(command, "-t") == 0)
        ok = showTable(file);
    else
    {
        printf("Error: unknown command \"%s\"\n\n", command);
        printUsage(argv[0]);
        return 1;
    }
    return ok ? 0 : 1;
}

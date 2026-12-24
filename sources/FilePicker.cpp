// FilePicker.cpp
#include "FilePicker.h"
#include <string.h>
#include <windows.h>
#include <commdlg.h>

#ifdef _MSC_VER
#pragma comment(lib, "comdlg32.lib")     // links the Windows dialog library automatically
#endif

bool pickFile(char* path, int size, bool onlyCom)
{
    OPENFILENAMEA ofn;
    memset(&ofn, 0, sizeof(ofn));        // clear every field first
    path[0] = '\0';

    ofn.lStructSize  = sizeof(ofn);
    ofn.lpstrFilter  = "All files (*.*)\0*.*\0Compressed files (*.com)\0*.com\0";
    ofn.nFilterIndex = onlyCom ? 2 : 1;  // which filter is selected at the start
    ofn.lpstrFile    = path;             // the chosen path is written here
    ofn.nMaxFile     = size;
    ofn.lpstrTitle   = onlyCom ? "Choose the .com file to decompress" : "Choose the file";
    // NOCHANGEDIR: keeps the program's current folder as it was
    ofn.Flags        = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;

    return GetOpenFileNameA(&ofn) != 0;
}

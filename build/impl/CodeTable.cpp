// CodeTable.cpp
#include "CodeTable.h"

CodeTable::CodeTable()
{
    clear();
}

void CodeTable::clear()
{
    for (int i = 0; i < SYMBOL_COUNT; i++)
    {
        codes[i][0] = '\0';
        lengths[i] = 0;
    }
}

bool CodeTable::set(int symbol, const char* bits)
{
    int len = 0;
    while (bits[len] != '\0')
    {
        if (bits[len] != '0' && bits[len] != '1')
            return false;
        if (len >= MAX_CODE_LENGTH)
            return false;
        codes[symbol][len] = bits[len];
        len++;
    }
    if (len == 0)
        return false;

    codes[symbol][len] = '\0';
    lengths[symbol] = len;
    return true;
}

int CodeTable::symbolCount() const
{
    int n = 0;
    for (int i = 0; i < SYMBOL_COUNT; i++)
        if (lengths[i] > 0)
            n++;
    return n;
}

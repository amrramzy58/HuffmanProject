// FrequencyTable.cpp
#include "FrequencyTable.h"
#include <stdio.h>

FrequencyTable::FrequencyTable()
{
    clear();
}

void FrequencyTable::clear()
{
    for (int i = 0; i < SYMBOL_COUNT; i++)
        counts[i] = 0;
}

void FrequencyTable::build(const char* data, long size)
{
    clear();
    for (long i = 0; i < size; i++)
        counts[(unsigned char)data[i]]++;       // (unsigned char) so the index is 0..255
}

int FrequencyTable::uniqueCount() const
{
    int n = 0;
    for (int i = 0; i < SYMBOL_COUNT; i++)
        if (counts[i] > 0)
            n++;
    return n;
}

long FrequencyTable::total() const
{
    long sum = 0;
    for (int i = 0; i < SYMBOL_COUNT; i++)
        sum += counts[i];
    return sum;
}

void FrequencyTable::describeSymbol(int s, char* out)
{
    if (s == ' ')
        sprintf(out, "SPACE");
    else if (s == '\n')
        sprintf(out, "\\n");
    else if (s == '\r')
        sprintf(out, "\\r");
    else if (s == '\t')
        sprintf(out, "\\t");
    else if (s > 32 && s < 127)
        sprintf(out, "'%c'", s);
    else
        sprintf(out, "0x%02X", s);
}

void FrequencyTable::print(const CodeTable* codes) const
{
    // collect the bytes that appear, then insertion-sort them by frequency (highest first)
    int order[SYMBOL_COUNT];
    int n = 0;
    for (int i = 0; i < SYMBOL_COUNT; i++)
        if (counts[i] > 0)
            order[n++] = i;

    for (int i = 1; i < n; i++)
    {
        int key = order[i];
        int j = i - 1;
        while (j >= 0 && (counts[order[j]] < counts[key] ||
                         (counts[order[j]] == counts[key] && order[j] > key)))
        {
            order[j + 1] = order[j];
            j--;
        }
        order[j + 1] = key;
    }

    printf("  %-6s%-8s%12s", "Byte", "Char", "Frequency");
    if (codes != NULL)
        printf("   Code");
    printf("\n  ------------------------------------------\n");

    char desc[16];
    for (int i = 0; i < n; i++)
    {
        int s = order[i];
        describeSymbol(s, desc);
        printf("  %-6d%-8s%12ld", s, desc, counts[s]);
        if (codes != NULL)
            printf("   %s", codes->get(s));
        printf("\n");
    }
    printf("  Unique symbols: %d, total bytes: %ld\n", n, total());
}

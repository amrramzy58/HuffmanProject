#pragma once
#include <stdio.h> 
#include "CodeTable.h"

class FrequencyTable
{
public:  
    FrequencyTable(); //constructor

    void clear();
    void build(const char* data, long size);   
    long get(int symbol) const
    {
        return counts[symbol];
    } 
    int  uniqueCount() const;
    long total() const;

    void print(const CodeTable* codes = NULL) const;
    
    static void describeSymbol(int symbol, char* out);

private:
    long counts[SYMBOL_COUNT];
};
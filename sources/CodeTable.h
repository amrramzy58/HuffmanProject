#pragma once

const int SYMBOL_COUNT = 256;
const int MAX_CODE_LENGTH = 256;

class CodeTable
{
public:
    CodeTable(); //constructor

    void clear(); //bykhaly el gadwal fady
    bool set(int symbol, const char* bits);             // false if the code is not valid
    bool has(int symbol) const         
    {
        return lengths[symbol] > 0; //we'll get the code if it's bigger than 0
    }
    
    const char* get(int symbol) const   //code el harf
    {
        return codes[symbol];
    }

    int  length(int symbol) const       //tool el code
    {
        return lengths[symbol];
    }
    
    int  symbolCount() const;

private:
    char codes[SYMBOL_COUNT][MAX_CODE_LENGTH + 1]; // +1 3shan bnzwd 0 fel akher kol mra
    int  lengths[SYMBOL_COUNT];
};

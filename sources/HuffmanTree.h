#pragma once 
#include "HuffmanNode.h"
#include "FrequencyTable.h"
#include "CodeTable.h"

class HuffmanTree
{
public:
    HuffmanTree();
    ~HuffmanTree();

    bool buildFromFrequencies(const FrequencyTable& table);     // Returns fals if the table empty
    void generateCodes(CodeTable& codes) const; //left edge '0', right edge '1', algorithm filling the tablee

    // Returns false if the codes are not a valid prefix code (damaged .cod file).
    bool buildFromCodes(const CodeTable& codes); // used when decompressing: makes the tree again from the saved codes

    const HuffmanNode* getRoot() const 
    {
        return root;
    }     // gives read-only access to the root so the decoder can walk the tree
    void clear();

private:
    HuffmanNode* root;

    static void destroy(HuffmanNode* node);     //recursion, static = needs no tree object
    static void generateCodesRec(const HuffmanNode* node, char* path, int depth, CodeTable& codes);
    //recursion, path = the 0/1 characters so far, depth = how many are written, when it reaches a leaf it saves the path as that byte's code

    HuffmanTree(const HuffmanTree&);
    HuffmanTree& operator=(const HuffmanTree&);
};
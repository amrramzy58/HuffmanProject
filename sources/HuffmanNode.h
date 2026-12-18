// HuffmanNode.h
// Node of the Huffman tree (same idea as TreeNode in the BST lecture).
//   - leaf     : holds a symbol (0..255) and how many times it appears
//   - internal : holds the sum of its two children, no symbol
#pragma once
#include <stdio.h>      // for NULL

struct HuffmanNode
{
    int          symbol;    // meaningful only for a leaf
    long         freq;      // number of occurrences (sum of the children for internal nodes)
    bool         leaf;
    HuffmanNode* left;      // edge '0'
    HuffmanNode* right;     // edge '1'

    // empty internal node
    HuffmanNode()
    {
        symbol = 0;
        freq = 0;
        leaf = false;
        left = NULL;
        right = NULL;
    }

    // leaf node
    HuffmanNode(int s, long f)
    {
        symbol = s;
        freq = f;
        leaf = true;
        left = NULL;
        right = NULL;
    }
};

//   - leaf     : btshel a symbol (0..255) and how many times it appears
//   - internal : btshel el sum of its two children, mn gher symbol
#pragma once  // 3shan el file yt3ml include mara wahda bas fe kol .cpp, fa el struct myt3arfsh mrten
#include <stdio.h>

struct HuffmanNode  // bn struct node lel tree 3adya
{
    int          symbol;    // el byte (men 0 le 255), bas fel leaf
    long         freq;      // 3added mar3at zohoor el byte (fel internal = magmoo3 el etnein elly te7to)
    bool         leaf;      // true lw de leaf, false lw internal
    HuffmanNode* left; 
    HuffmanNode* right;

    // constructor lw el internal node fadya
    HuffmanNode()
    {
        symbol = 0;         // mfesh byte, nkhlha 0
        freq = 0;           // mntky baa ybaa b sefr sahsah m3aya @omar
        leaf = false;       // di mesh leaf zy ma zbtnaha fo2
        left = NULL;
        right = NULL;
    }

    // constructor l el leaf bel byte (s) wel frequency (f) bta3to
    HuffmanNode(int s, long f)
    {
        symbol = s;    
        freq = f;
        leaf = true;
        left = NULL;
        right = NULL;
    }
};
// HuffmanTree.cpp
#include "HuffmanTree.h"
#include "SortedList.h"

HuffmanTree::HuffmanTree()
{
    root = NULL;
}

HuffmanTree::~HuffmanTree()
{
    clear();
}

void HuffmanTree::destroy(HuffmanNode* node)
{
    if (node == NULL)
        return;
    destroy(node->left);        // delete the children first (post-order)
    destroy(node->right);
    delete node;
}

void HuffmanTree::clear()
{
    destroy(root);
    root = NULL;
}

bool HuffmanTree::buildFromFrequencies(const FrequencyTable& table)
{
    clear();
    SortedList list;

    // 1) one leaf for every byte that appears in the file
    for (int s = 0; s < SYMBOL_COUNT; s++)
        if (table.get(s) > 0)
            list.insert(new HuffmanNode(s, table.get(s)));

    if (list.isEmpty())
        return false;           // empty file -> no tree

    // 2) take the two smallest nodes, join them under a new node, put it back
    while (list.size() > 1)
    {
        HuffmanNode* first = list.removeFirst();
        HuffmanNode* second = list.removeFirst();

        HuffmanNode* parent = new HuffmanNode();
        parent->left = first;
        parent->right = second;
        parent->freq = first->freq + second->freq;
        list.insert(parent);
    }

    // 3) the last node left is the root
    root = list.removeFirst();
    return true;
}

void HuffmanTree::generateCodesRec(const HuffmanNode* node, char* path, int depth, CodeTable& codes)
{
    if (node == NULL)
        return;

    if (node->leaf)                     // the path we walked is the code of this byte
    {
        path[depth] = '\0';
        codes.set(node->symbol, path);
        return;
    }
    if (depth >= MAX_CODE_LENGTH)
        return;                         // cannot happen with 256 symbols, only a safety check

    path[depth] = '0';
    generateCodesRec(node->left, path, depth + 1, codes);
    path[depth] = '1';
    generateCodesRec(node->right, path, depth + 1, codes);
}

void HuffmanTree::generateCodes(CodeTable& codes) const
{
    codes.clear();
    if (root == NULL)
        return;

    // Only one different byte in the file: the root is a leaf without edges.
    // We give it the 1-bit code "0" so every byte still produces output.
    if (root->leaf)
    {
        codes.set(root->symbol, "0");
        return;
    }

    char path[MAX_CODE_LENGTH + 1];
    generateCodesRec(root, path, 0, codes);
}

bool HuffmanTree::buildFromCodes(const CodeTable& codes)
{
    clear();
    root = new HuffmanNode();           // empty internal node
    int inserted = 0;

    for (int s = 0; s < SYMBOL_COUNT; s++)
    {
        if (!codes.has(s))
            continue;

        const char* bits = codes.get(s);
        int len = codes.length(s);
        HuffmanNode* node = root;

        for (int i = 0; i < len; i++)
        {
            if (node->leaf)
                return false;           // another code is the beginning of this one

            bool last = (i == len - 1);

            if (bits[i] == '0')
            {
                if (node->left == NULL)
                    node->left = last ? new HuffmanNode(s, 0) : new HuffmanNode();
                else if (last)
                    return false;       // duplicate code, or the beginning of another code
                node = node->left;
            }
            else
            {
                if (node->right == NULL)
                    node->right = last ? new HuffmanNode(s, 0) : new HuffmanNode();
                else if (last)
                    return false;
                node = node->right;
            }
        }
        inserted++;
    }
    return inserted > 0;
}

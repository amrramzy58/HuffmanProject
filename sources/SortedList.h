// A linked list kept sorted by count, smallest first. so we can always take the two smallest nodes
// It works as the priority queue of the Huffman algorithm.
#pragma once
#include "HuffmanNode.h"

struct ListNode
{
    HuffmanNode* tree;          // treenode poniter
    ListNode* next;          // next node fel linked list

    ListNode()                  // constructor
    {
        tree = NULL;
        next = NULL;
    }
};

class SortedList
{
    ListNode* header;
    int       count;

    ListNode* insertSorted(ListNode* h, HuffmanNode* t);  // function private btrbot el nodes 

    // copying would cause a double delete, w tmp = sorted mynf3sh bardo
    SortedList(const SortedList&); 
    SortedList& operator=(const SortedList&);

public:
    SortedList();
    ~SortedList();

    void         insert(HuffmanNode* t);    // "Declaration" keeps the list sorted (welly zy b3d byego ala hasab el a2damya)
    HuffmanNode* removeFirst();             // "Declaration" removes the smallest
    
    int  size() const 
    { 
        return count; 
    }          
    bool isEmpty() const 
    {
        return count == 0; 
    }
};
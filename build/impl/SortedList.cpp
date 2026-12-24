// SortedList.cpp
#include "SortedList.h"

SortedList::SortedList()
{
    header = NULL;
    count = 0;
}

SortedList::~SortedList()
{
    // The list does not own the trees (they belong to HuffmanTree), only its own nodes.
    while (header != NULL)
        removeFirst();
}

ListNode* SortedList::insertSorted(ListNode* h, HuffmanNode* t)
{
    ListNode* n = new ListNode();
    n->tree = t;

    // goes first: the list is empty, or t is smaller than the first node
    if (h == NULL || t->freq < h->tree->freq)
    {
        n->next = h;
        return n;
    }

    // otherwise walk until the next node is bigger (equal ones stay before t)
    ListNode* it = h;
    while (it->next != NULL && it->next->tree->freq <= t->freq)
        it = it->next;

    n->next = it->next;
    it->next = n;
    return h;
}

void SortedList::insert(HuffmanNode* t)
{
    header = insertSorted(header, t);
    count++;
}

HuffmanNode* SortedList::removeFirst()
{
    if (header == NULL)
        return NULL;

    ListNode* tmp = header;
    HuffmanNode* t = tmp->tree;
    header = header->next;
    delete tmp;
    count--;
    return t;
}

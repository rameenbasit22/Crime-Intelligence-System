#include "history_list.h"
using namespace std;

HistoryList::HistoryList()
{
    head = nullptr;
    tail = nullptr;
    count = 0;
}

HistoryList::~HistoryList()
{
    HistoryNode *node = head;
    while (node != nullptr)
    {
        HistoryNode *next = node->next;
        delete node;
        node = next;
    }
}

void HistoryList::append(const HistoryEntry &entry)
{
    HistoryNode *fresh = new HistoryNode;
    fresh->entry = entry;
    fresh->prev = tail;
    fresh->next = nullptr;

    if (tail == nullptr)
    {
        head = fresh;
    }
    else
    {
        tail->next = fresh;
    }
    tail = fresh;
    count++;
}

int HistoryList::size() const
{
    return count;
}

void HistoryList::newest_first(int limit, vector<HistoryEntry> &out) const
{
    out.clear();
    HistoryNode *node = tail;
    while (node != nullptr && (int)out.size() < limit)
    {
        out.push_back(node->entry);
        node = node->prev;
    }
}

void HistoryList::oldest_first(int limit, vector<HistoryEntry> &out) const
{
    out.clear();
    HistoryNode *node = head;
    while (node != nullptr && (int)out.size() < limit)
    {
        out.push_back(node->entry);
        node = node->next;
    }
}

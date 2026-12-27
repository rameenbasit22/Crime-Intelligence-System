#ifndef HISTORY_LIST_H
#define HISTORY_LIST_H
#include "history_entry.h"
#include <vector>
using namespace std;

struct HistoryNode
{
    HistoryEntry entry;
    HistoryNode *prev;
    HistoryNode *next;
};

class HistoryList
{
public:
    HistoryList();
    ~HistoryList();
    HistoryList(const HistoryList &other) = delete;
    HistoryList &operator=(const HistoryList &other) = delete;

    void append(const HistoryEntry &entry);
    int size() const;
    void newest_first(int limit, vector<HistoryEntry> &out) const;
    void oldest_first(int limit, vector<HistoryEntry> &out) const;

private:
    HistoryNode *head;
    HistoryNode *tail;
    int count;
};
#endif

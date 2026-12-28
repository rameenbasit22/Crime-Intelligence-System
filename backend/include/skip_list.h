#ifndef SKIP_LIST_H
#define SKIP_LIST_H
#include "history_entry.h"
#include <vector>
using namespace std;

const int SKIP_MAX_LEVEL = 16;

struct SkipNode
{
    HistoryEntry entry;
    vector<SkipNode *> next;
};

class SkipList
{
public:
    SkipList();
    ~SkipList();
    SkipList(const SkipList &other) = delete;
    SkipList &operator=(const SkipList &other) = delete;

    void insert(const HistoryEntry &entry);
    void range(long long from, long long to, int limit, vector<HistoryEntry> &out) const;
    int size() const;

private:
    SkipNode *head;
    int level;
    int count;

    bool comes_before(const HistoryEntry &a, const HistoryEntry &b) const;
    int random_level() const;
};
#endif

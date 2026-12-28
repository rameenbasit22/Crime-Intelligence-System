#include "skip_list.h"
#include <cstdlib>
#include <cstring>
using namespace std;

SkipList::SkipList()
{
    head = new SkipNode;
    memset(&head->entry, 0, sizeof(HistoryEntry));
    head->next.assign(SKIP_MAX_LEVEL, nullptr);
    level = 1;
    count = 0;
}

SkipList::~SkipList()
{
    SkipNode *node = head;
    while (node != nullptr)
    {
        SkipNode *next = node->next[0];
        delete node;
        node = next;
    }
}

bool SkipList::comes_before(const HistoryEntry &a, const HistoryEntry &b) const
{
    if (a.timestamp != b.timestamp)
    {
        return a.timestamp < b.timestamp;
    }
    return a.entry_id < b.entry_id;
}

int SkipList::random_level() const
{
    int result = 1;
    while (result < SKIP_MAX_LEVEL && rand() % 2 == 0)
    {
        result++;
    }
    return result;
}

void SkipList::insert(const HistoryEntry &entry)
{
    SkipNode *update[SKIP_MAX_LEVEL];
    SkipNode *node = head;
    for (int i = level - 1; i >= 0; i--)
    {
        while (node->next[i] != nullptr && comes_before(node->next[i]->entry, entry))
        {
            node = node->next[i];
        }
        update[i] = node;
    }

    int new_level = random_level();
    if (new_level > level)
    {
        for (int i = level; i < new_level; i++)
        {
            update[i] = head;
        }
        level = new_level;
    }

    SkipNode *fresh = new SkipNode;
    fresh->entry = entry;
    fresh->next.assign(new_level, nullptr);
    for (int i = 0; i < new_level; i++)
    {
        fresh->next[i] = update[i]->next[i];
        update[i]->next[i] = fresh;
    }
    count++;
}

void SkipList::range(long long from, long long to, int limit, vector<HistoryEntry> &out) const
{
    out.clear();

    SkipNode *node = head;
    for (int i = level - 1; i >= 0; i--)
    {
        while (node->next[i] != nullptr && node->next[i]->entry.timestamp < from)
        {
            node = node->next[i];
        }
    }

    node = node->next[0];
    while (node != nullptr && node->entry.timestamp <= to && (int)out.size() < limit)
    {
        out.push_back(node->entry);
        node = node->next[0];
    }
}

int SkipList::size() const
{
    return count;
}

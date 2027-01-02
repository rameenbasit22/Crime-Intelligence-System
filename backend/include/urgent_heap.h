#ifndef URGENT_HEAP_H
#define URGENT_HEAP_H
#include <vector>
using namespace std;

struct HeapItem
{
    int case_id;
    int severity;
    int priority;
};

class UrgentHeap
{
public:
    void build(const vector<HeapItem> &list);
    void insert(const HeapItem &item);
    bool remove_max(HeapItem &item);
    int size() const;

private:
    vector<HeapItem> items;

    bool more_urgent(const HeapItem &a, const HeapItem &b) const;
    void sift_up(int index);
    void sift_down(int index);
};
#endif
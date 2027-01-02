#include "urgent_heap.h"
using namespace std;

bool UrgentHeap::more_urgent(const HeapItem &a, const HeapItem &b) const
{
    if (a.severity != b.severity)
    {
        return a.severity > b.severity;
    }
    if (a.priority != b.priority)
    {
        return a.priority > b.priority;
    }
    return a.case_id < b.case_id;
}

void UrgentHeap::sift_up(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;
        if (!more_urgent(items[index], items[parent]))
        {
            return;
        }
        HeapItem temp = items[index];
        items[index] = items[parent];
        items[parent] = temp;
        index = parent;
    }
}

void UrgentHeap::sift_down(int index)
{
    int total = (int)items.size();
    while (true)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int best = index;
        if (left < total && more_urgent(items[left], items[best]))
        {
            best = left;
        }
        if (right < total && more_urgent(items[right], items[best]))
        {
            best = right;
        }
        if (best == index)
        {
            return;
        }
        HeapItem temp = items[index];
        items[index] = items[best];
        items[best] = temp;
        index = best;
    }
}

void UrgentHeap::build(const vector<HeapItem> &list)
{
    items = list;
    for (int i = (int)items.size() / 2 - 1; i >= 0; i--)
    {
        sift_down(i);
    }
}

void UrgentHeap::insert(const HeapItem &item)
{
    items.push_back(item);
    sift_up((int)items.size() - 1);
}

bool UrgentHeap::remove_max(HeapItem &item)
{
    if (items.empty())
    {
        return false;
    }
    item = items[0];
    items[0] = items[items.size() - 1];
    items.pop_back();
    if (!items.empty())
    {
        sift_down(0);
    }
    return true;
}

int UrgentHeap::size() const
{
    return (int)items.size();
}
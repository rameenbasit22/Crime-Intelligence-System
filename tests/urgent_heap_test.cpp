#include "urgent_heap.h"
#include <cstdlib>
#include <iostream>
using namespace std;

static HeapItem make_item(int id, int severity, int priority)
{
    HeapItem h;
    h.case_id = id;
    h.severity = severity;
    h.priority = priority;
    return h;
}

int main()
{
    int failed = 0;
    UrgentHeap heap;
    HeapItem top;

    if (heap.size() != 0 || heap.remove_max(top))
    {
        cout << "empty heap failed" << endl;
        failed++;
    }

    heap.insert(make_item(1, 5, 5));
    heap.insert(make_item(2, 9, 1));
    heap.insert(make_item(3, 9, 7));
    heap.insert(make_item(4, 2, 10));
    heap.insert(make_item(5, 9, 7));

    if (heap.size() != 5)
    {
        cout << "size failed" << endl;
        failed++;
    }

    int expected[5] = {3, 5, 2, 1, 4};
    bool order = true;
    for (int i = 0; i < 5; i++)
    {
        if (!heap.remove_max(top) || top.case_id != expected[i])
        {
            order = false;
        }
    }
    if (!order || heap.size() != 0)
    {
        cout << "removal order failed" << endl;
        failed++;
    }

    vector<HeapItem> list;
    for (int i = 1; i <= 2000; i++)
    {
        list.push_back(make_item(i, 1 + rand() % 10, 1 + rand() % 10));
    }
    UrgentHeap built;
    built.build(list);
    if (built.size() != 2000)
    {
        cout << "build size failed" << endl;
        failed++;
    }

    HeapItem previous = make_item(0, 99, 99);
    bool sorted = true;
    int taken = 0;
    while (built.remove_max(top))
    {
        taken++;
        bool not_more_urgent = top.severity < previous.severity ||
                               (top.severity == previous.severity && top.priority < previous.priority) ||
                               (top.severity == previous.severity && top.priority == previous.priority && top.case_id > previous.case_id);
        if (!not_more_urgent)
        {
            sorted = false;
        }
        previous = top;
    }
    if (!sorted || taken != 2000)
    {
        cout << "build then remove all failed" << endl;
        failed++;
    }

    UrgentHeap mixed;
    mixed.build(vector<HeapItem>());
    mixed.insert(make_item(7, 3, 3));
    mixed.insert(make_item(8, 8, 8));
    mixed.remove_max(top);
    mixed.insert(make_item(9, 10, 1));
    if (!mixed.remove_max(top) || top.case_id != 9 || !mixed.remove_max(top) || top.case_id != 7)
    {
        cout << "insert after remove failed" << endl;
        failed++;
    }

    if (failed == 0)
    {
        cout << "all urgent heap tests passed" << endl;
    }
    return failed;
}
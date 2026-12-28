#include "skip_list.h"
#include <cstdlib>
#include <cstring>
#include <iostream>
using namespace std;

static HistoryEntry make_entry(int id, long long time)
{
    HistoryEntry e;
    memset(&e, 0, sizeof(e));
    e.entry_id = id;
    e.timestamp = time;
    e.user_id = 1;
    e.action_type = ACTION_ADD;
    e.record_type = RECORD_CASE;
    e.record_id = id;
    return e;
}

int main()
{
    int failed = 0;
    SkipList list;
    vector<HistoryEntry> out;

    list.range(0, 1000000, 10, out);
    if (list.size() != 0 || !out.empty())
    {
        cout << "empty list failed" << endl;
        failed++;
    }

    list.insert(make_entry(1, 500));
    list.insert(make_entry(2, 100));
    list.insert(make_entry(3, 300));
    list.insert(make_entry(4, 400));
    list.insert(make_entry(5, 200));

    list.range(0, 1000, 10, out);
    if (list.size() != 5 || out.size() != 5 || out[0].timestamp != 100 || out[1].timestamp != 200 ||
        out[2].timestamp != 300 || out[3].timestamp != 400 || out[4].timestamp != 500)
    {
        cout << "sorted order failed" << endl;
        failed++;
    }

    list.range(200, 400, 10, out);
    if (out.size() != 3 || out[0].entry_id != 5 || out[2].entry_id != 4)
    {
        cout << "range with both bounds included failed" << endl;
        failed++;
    }

    list.range(201, 399, 10, out);
    if (out.size() != 1 || out[0].entry_id != 3)
    {
        cout << "range between values failed" << endl;
        failed++;
    }

    list.range(600, 900, 10, out);
    if (!out.empty())
    {
        cout << "range after everything failed" << endl;
        failed++;
    }
    list.range(0, 50, 10, out);
    if (!out.empty())
    {
        cout << "range before everything failed" << endl;
        failed++;
    }
    list.range(400, 200, 10, out);
    if (!out.empty())
    {
        cout << "from after to failed" << endl;
        failed++;
    }

    list.range(0, 1000, 2, out);
    if (out.size() != 2 || out[1].timestamp != 200)
    {
        cout << "limit failed" << endl;
        failed++;
    }

    list.insert(make_entry(9, 300));
    list.insert(make_entry(7, 300));
    list.range(300, 300, 10, out);
    if (out.size() != 3 || out[0].entry_id != 3 || out[1].entry_id != 7 || out[2].entry_id != 9)
    {
        cout << "same timestamp failed" << endl;
        failed++;
    }

    SkipList big;
    int total = 20000;
    for (int i = 1; i <= total; i++)
    {
        big.insert(make_entry(i, rand() % 5000));
    }
    big.range(0, 5000, total, out);
    bool sorted = (int)out.size() == total;
    for (size_t i = 1; i < out.size() && sorted; i++)
    {
        if (out[i - 1].timestamp > out[i].timestamp)
        {
            sorted = false;
        }
    }
    if (!sorted || big.size() != total)
    {
        cout << "many random inserts failed" << endl;
        failed++;
    }

    int expected = 0;
    for (size_t i = 0; i < out.size(); i++)
    {
        if (out[i].timestamp >= 1000 && out[i].timestamp <= 1999)
        {
            expected++;
        }
    }
    big.range(1000, 1999, total, out);
    if ((int)out.size() != expected || out.empty() || out[0].timestamp < 1000 || out[out.size() - 1].timestamp > 1999)
    {
        cout << "big range failed" << endl;
        failed++;
    }

    SkipList in_order;
    for (int i = 1; i <= 5000; i++)
    {
        in_order.insert(make_entry(i, 1000 + i));
    }
    in_order.range(3000, 3004, 100, out);
    if (out.size() != 5 || out[0].timestamp != 3000 || out[4].timestamp != 3004)
    {
        cout << "increasing inserts failed" << endl;
        failed++;
    }

    if (failed == 0)
    {
        cout << "all skip list tests passed" << endl;
    }
    return failed;
}

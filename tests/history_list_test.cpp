#include "history_list.h"
#include <cstring>
#include <iostream>
using namespace std;

static HistoryEntry make_entry(int id)
{
    HistoryEntry e;
    memset(&e, 0, sizeof(e));
    e.entry_id = id;
    e.timestamp = 1000 + id;
    e.user_id = 1;
    e.action_type = ACTION_ADD;
    e.record_type = RECORD_CASE;
    e.record_id = id;
    strncpy(e.summary, "test entry", 95);
    return e;
}

int main()
{
    int failed = 0;
    HistoryList list;
    vector<HistoryEntry> out;

    list.newest_first(10, out);
    if (list.size() != 0 || !out.empty())
    {
        cout << "empty list failed" << endl;
        failed++;
    }

    for (int i = 1; i <= 5; i++)
    {
        list.append(make_entry(i));
    }
    if (list.size() != 5)
    {
        cout << "size failed" << endl;
        failed++;
    }

    list.newest_first(3, out);
    if (out.size() != 3 || out[0].entry_id != 5 || out[1].entry_id != 4 || out[2].entry_id != 3)
    {
        cout << "newest first failed" << endl;
        failed++;
    }

    list.oldest_first(2, out);
    if (out.size() != 2 || out[0].entry_id != 1 || out[1].entry_id != 2)
    {
        cout << "oldest first failed" << endl;
        failed++;
    }

    list.newest_first(100, out);
    if (out.size() != 5 || out[4].entry_id != 1)
    {
        cout << "limit bigger than size failed" << endl;
        failed++;
    }

    list.newest_first(0, out);
    if (!out.empty())
    {
        cout << "limit zero failed" << endl;
        failed++;
    }

    HistoryList big;
    for (int i = 1; i <= 10000; i++)
    {
        big.append(make_entry(i));
    }
    big.newest_first(1, out);
    if (big.size() != 10000 || out.size() != 1 || out[0].entry_id != 10000)
    {
        cout << "many entries failed" << endl;
        failed++;
    }
    big.oldest_first(1, out);
    if (out[0].entry_id != 1)
    {
        cout << "many entries oldest failed" << endl;
        failed++;
    }

    if (failed == 0)
    {
        cout << "all history list tests passed" << endl;
    }
    return failed;
}

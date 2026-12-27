#include "history_storage.h"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
using namespace std;

static HistoryEntry make_entry(int id, const char *summary)
{
    HistoryEntry e;
    memset(&e, 0, sizeof(e));
    e.entry_id = id;
    e.timestamp = 5000 + id;
    e.user_id = 2;
    e.action_type = ACTION_UPDATE;
    e.record_type = RECORD_CASE;
    e.record_id = 40 + id;
    strncpy(e.summary, summary, 95);
    return e;
}

static long file_size(const char *name)
{
    ifstream in(name, ios::binary | ios::ate);
    if (!in.is_open())
    {
        return -1;
    }
    return (long)in.tellg();
}

int main()
{
    int failed = 0;
    const char *file = "history_test.bin";
    remove(file);

    if (sizeof(HistoryEntry) != 128)
    {
        cout << "record size failed" << endl;
        failed++;
    }

    vector<HistoryEntry> loaded;
    if (HistoryStorage::load_entries(loaded, file))
    {
        cout << "load missing file failed" << endl;
        failed++;
    }

    HistoryStorage::append_entry(make_entry(1, "first"), file);
    HistoryStorage::append_entry(make_entry(2, "second"), file);
    HistoryStorage::append_entry(make_entry(3, "third"), file);

    if (file_size(file) != 12 + 3 * 128)
    {
        cout << "file size failed" << endl;
        failed++;
    }

    if (!HistoryStorage::load_entries(loaded, file) || loaded.size() != 3 || loaded[0].entry_id != 1 ||
        loaded[2].entry_id != 3 || string(loaded[1].summary) != "second" || loaded[2].record_id != 43 ||
        loaded[2].timestamp != 5003)
    {
        cout << "load entries failed" << endl;
        failed++;
    }

    vector<HistoryEntry> before = loaded;
    HistoryStorage::append_entry(make_entry(4, "fourth"), file);
    HistoryStorage::load_entries(loaded, file);
    bool old_unchanged = loaded.size() == 4;
    for (size_t i = 0; i < before.size() && old_unchanged; i++)
    {
        if (memcmp(&before[i], &loaded[i], sizeof(HistoryEntry)) != 0)
        {
            old_unchanged = false;
        }
    }
    if (!old_unchanged)
    {
        cout << "old entries changed failed" << endl;
        failed++;
    }

    {
        ofstream broken(file, ios::binary | ios::trunc);
        broken << "NOPE garbage";
    }
    if (HistoryStorage::load_entries(loaded, file) || HistoryStorage::append_entry(make_entry(5, "x"), file))
    {
        cout << "damaged file accepted failed" << endl;
        failed++;
    }

    remove(file);
    if (failed == 0)
    {
        cout << "all history storage tests passed" << endl;
    }
    return failed;
}

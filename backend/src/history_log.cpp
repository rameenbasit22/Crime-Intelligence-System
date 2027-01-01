#include "history_log.h"
#include "history_storage.h"
#include <cstring>
#include <fstream>
using namespace std;

HistoryLog::HistoryLog(const string &history_file)
{
    file = history_file;
    next_id = 1;
}

bool HistoryLog::load()
{
    unique_lock<mutex> guard(lock);

    ifstream probe(file, ios::binary);
    if (!probe.is_open())
    {
        return true;
    }
    probe.close();

    vector<HistoryEntry> entries;
    if (!HistoryStorage::load_entries(entries, file.c_str()))
    {
        return false;
    }
    for (size_t i = 0; i < entries.size(); i++)
    {
        list.append(entries[i]);
        by_time.insert(entries[i]);
    }
    next_id = (int)entries.size() + 1;
    return true;
}

bool HistoryLog::record(int user_id, int action_type, int record_type, int record_id, const string &summary, long long now)
{
    unique_lock<mutex> guard(lock);

    HistoryEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.entry_id = next_id;
    entry.timestamp = now;
    entry.user_id = user_id;
    entry.action_type = action_type;
    entry.record_type = record_type;
    entry.record_id = record_id;
    strncpy(entry.summary, summary.c_str(), sizeof(entry.summary) - 1);

    if (!HistoryStorage::append_entry(entry, file.c_str()))
    {
        return false;
    }
    list.append(entry);
    by_time.insert(entry);
    next_id++;
    return true;
}

void HistoryLog::latest(int limit, vector<HistoryEntry> &out)
{
    unique_lock<mutex> guard(lock);
    list.newest_first(limit, out);
}

void HistoryLog::between(long long from, long long to, int limit, vector<HistoryEntry> &out)
{
    unique_lock<mutex> guard(lock);
    by_time.range(from, to, limit, out);
}

int HistoryLog::count()
{
    unique_lock<mutex> guard(lock);
    return list.size();
}
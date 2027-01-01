#ifndef HISTORY_LOG_H
#define HISTORY_LOG_H
#include "history_list.h"
#include "skip_list.h"
#include <mutex>
#include <string>
using namespace std;

class HistoryLog
{
public:
    HistoryLog(const string &history_file);

    bool load();
    bool record(int user_id, int action_type, int record_type, int record_id, const string &summary, long long now);
    void latest(int limit, vector<HistoryEntry> &out);
    void between(long long from, long long to, int limit, vector<HistoryEntry> &out);
    int count();

private:
    string file;
    HistoryList list;
    SkipList by_time;
    int next_id;
    mutex lock;
};
#endif
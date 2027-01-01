#include "history_log.h"
#include <cstdio>
#include <iostream>
using namespace std;

int main()
{
    int failed = 0;
    const char *file = "history_log_test.bin";
    remove(file);

    {
        HistoryLog log(file);
        if (!log.load() || log.count() != 0)
        {
            cout << "load without file failed" << endl;
            failed++;
        }

        log.record(1, ACTION_SIGNUP, RECORD_USER, 1, "New account created", 100);
        log.record(1, ACTION_CONFIG, RECORD_CONFIG, 0, "Changed settings: max_actions", 200);
        log.record(2, ACTION_ADD, RECORD_CASE, 7, "Added case 7", 300);

        vector<HistoryEntry> out;
        log.latest(2, out);
        if (log.count() != 3 || out.size() != 2 || out[0].entry_id != 3 || out[1].entry_id != 2 ||
            out[0].timestamp != 300 || out[0].user_id != 2 || out[0].record_id != 7)
        {
            cout << "record and latest failed" << endl;
            failed++;
        }

        log.between(150, 300, 10, out);
        if (out.size() != 2 || out[0].entry_id != 2 || out[1].entry_id != 3)
        {
            cout << "between failed" << endl;
            failed++;
        }

        string longtext(300, 'x');
        log.record(1, ACTION_UPDATE, RECORD_CASE, 7, longtext, 400);
        log.latest(1, out);
        if (string(out[0].summary).size() != 95)
        {
            cout << "long summary failed" << endl;
            failed++;
        }
    }

    {
        HistoryLog again(file);
        if (!again.load() || again.count() != 4)
        {
            cout << "reload after restart failed" << endl;
            failed++;
        }

        vector<HistoryEntry> out;
        again.latest(10, out);
        if (out.size() != 4 || out[3].entry_id != 1 || string(out[3].summary) != "New account created")
        {
            cout << "reloaded order failed" << endl;
            failed++;
        }

        again.between(0, 250, 10, out);
        if (out.size() != 2 || out[0].entry_id != 1 || out[1].entry_id != 2)
        {
            cout << "between after restart failed" << endl;
            failed++;
        }

        again.record(3, ACTION_DELETE, RECORD_CASE, 7, "Deleted case 7", 500);
        again.latest(1, out);
        if (out[0].entry_id != 5 || again.count() != 5)
        {
            cout << "ids continue after restart failed" << endl;
            failed++;
        }
        again.between(500, 500, 10, out);
        if (out.size() != 1 || out[0].entry_id != 5)
        {
            cout << "between finds new entry failed" << endl;
            failed++;
        }
    }

    {
        HistoryLog nowhere("/nonexistent_folder/history.bin");
        if (nowhere.record(1, ACTION_ADD, RECORD_CASE, 1, "x", 1) || nowhere.count() != 0)
        {
            cout << "failed write kept in memory failed" << endl;
            failed++;
        }
    }

    remove(file);
    if (failed == 0)
    {
        cout << "all history log tests passed" << endl;
    }
    return failed;
}
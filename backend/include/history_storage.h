#ifndef HISTORY_STORAGE_H
#define HISTORY_STORAGE_H
#include "history_entry.h"
#include <vector>
using namespace std;

class HistoryStorage
{
public:
    static bool append_entry(const HistoryEntry &entry, const char *filename);
    static bool load_entries(vector<HistoryEntry> &entries, const char *filename);
};
#endif

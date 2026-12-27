#include "history_storage.h"
#include "file_header.h"
#include <cstring>
#include <fstream>
using namespace std;

static const char *MAGIC = "HIST";
static const int32_t VERSION = 1;
static const int HEADER_SIZE = sizeof(FileHeader);

static bool file_exists(const char *filename)
{
    ifstream in(filename, ios::binary);
    return in.is_open();
}

static bool read_count(const char *filename, int32_t &count)
{
    ifstream in(filename, ios::binary);
    if (!in.is_open())
    {
        return false;
    }
    return read_header(in, MAGIC, VERSION, count);
}

bool HistoryStorage::append_entry(const HistoryEntry &entry, const char *filename)
{
    int32_t count = 0;
    if (file_exists(filename))
    {
        if (!read_count(filename, count))
        {
            return false;
        }
    }
    else
    {
        ofstream create(filename, ios::binary);
        if (!create.is_open() || !write_header(create, MAGIC, VERSION, 0))
        {
            return false;
        }
        create.close();
    }

    fstream file(filename, ios::in | ios::out | ios::binary);
    if (!file.is_open())
    {
        return false;
    }
    file.seekp(HEADER_SIZE + (long long)count * sizeof(HistoryEntry));
    file.write((char *)&entry, sizeof(HistoryEntry));
    if (!file.good())
    {
        return false;
    }

    FileHeader h;
    memcpy(h.magic, MAGIC, 4);
    h.version = VERSION;
    h.count = count + 1;
    file.seekp(0);
    file.write((char *)&h, sizeof(h));
    return file.good();
}

bool HistoryStorage::load_entries(vector<HistoryEntry> &entries, const char *filename)
{
    int32_t count = 0;
    if (!read_count(filename, count))
    {
        return false;
    }
    ifstream in(filename, ios::binary);
    in.seekg(HEADER_SIZE);
    entries.clear();
    for (int i = 0; i < count; i++)
    {
        HistoryEntry e;
        in.read((char *)&e, sizeof(HistoryEntry));
        if (!in.good())
        {
            return false;
        }
        entries.push_back(e);
    }
    return true;
}

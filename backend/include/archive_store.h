#ifndef ARCHIVE_STORE_H
#define ARCHIVE_STORE_H
#include <cstdint>
#include <mutex>
#include <string>
#include <vector>
using namespace std;

struct ArchiveInfo
{
    int32_t archive_id;
    int64_t offset;
    int64_t timestamp;
    int32_t created_by;
    int32_t original_size;
    int32_t stored_size;
};

class ArchiveStore
{
public:
    ArchiveStore(const string &archive_file);

    bool load();
    bool create(const string &text, int user_id, long long now, ArchiveInfo &info);
    void list(vector<ArchiveInfo> &out);
    bool read(int archive_id, string &text);
    int count();

private:
    string file;
    vector<ArchiveInfo> infos;
    mutex lock;
};
#endif
#include "archive_store.h"
#include "file_header.h"
#include "huffman.h"
#include <cstring>
#include <fstream>
using namespace std;

static const char *MAGIC = "ARCH";
static const int32_t VERSION = 1;
static const int HEADER_SIZE = sizeof(FileHeader);

struct RecordHeader
{
    int32_t archive_id;
    int32_t symbol_count;
    int32_t original_size;
    int32_t data_bytes;
    int64_t timestamp;
    int32_t created_by;
    int32_t padding;
};

static long long record_size(const RecordHeader &h)
{
    return (long long)sizeof(RecordHeader) + (long long)h.symbol_count * sizeof(SymbolCount) + h.data_bytes;
}

ArchiveStore::ArchiveStore(const string &archive_file)
{
    file = archive_file;
}

bool ArchiveStore::load()
{
    unique_lock<mutex> guard(lock);
    infos.clear();

    ifstream in(file, ios::binary | ios::ate);
    if (!in.is_open())
    {
        return true;
    }
    long long file_size = in.tellg();
    in.seekg(0);

    int32_t count = 0;
    if (!read_header(in, MAGIC, VERSION, count))
    {
        return false;
    }

    long long offset = HEADER_SIZE;
    for (int i = 0; i < count; i++)
    {
        in.seekg(offset);
        RecordHeader h;
        in.read((char *)&h, sizeof(h));
        if (!in.good() || h.archive_id != i + 1 || h.symbol_count < 1 || h.symbol_count > 256 ||
            h.original_size < 1 || h.data_bytes < 0)
        {
            infos.clear();
            return false;
        }
        long long size = record_size(h);
        if (offset + size > file_size)
        {
            infos.clear();
            return false;
        }

        ArchiveInfo info;
        info.archive_id = h.archive_id;
        info.offset = offset;
        info.timestamp = h.timestamp;
        info.created_by = h.created_by;
        info.original_size = h.original_size;
        info.stored_size = (int32_t)size;
        infos.push_back(info);
        offset = offset + size;
    }
    return true;
}

bool ArchiveStore::create(const string &text, int user_id, long long now, ArchiveInfo &info)
{
    if (text.empty())
    {
        return false;
    }

    unique_lock<mutex> guard(lock);

    vector<SymbolCount> table;
    string data;
    if (!Huffman::encode(text, table, data))
    {
        return false;
    }

    ifstream probe(file, ios::binary);
    if (probe.is_open())
    {
        int32_t count = 0;
        if (!read_header(probe, MAGIC, VERSION, count) || count != (int32_t)infos.size())
        {
            return false;
        }
        probe.close();
    }
    else
    {
        ofstream create_file(file, ios::binary);
        if (!create_file.is_open() || !write_header(create_file, MAGIC, VERSION, 0))
        {
            return false;
        }
    }

    long long offset = HEADER_SIZE;
    if (!infos.empty())
    {
        offset = infos.back().offset + infos.back().stored_size;
    }

    RecordHeader h;
    memset(&h, 0, sizeof(h));
    h.archive_id = (int32_t)infos.size() + 1;
    h.symbol_count = (int32_t)table.size();
    h.original_size = (int32_t)text.size();
    h.data_bytes = (int32_t)data.size();
    h.timestamp = now;
    h.created_by = user_id;

    fstream out(file, ios::in | ios::out | ios::binary);
    if (!out.is_open())
    {
        return false;
    }
    out.seekp(offset);
    out.write((char *)&h, sizeof(h));
    out.write((char *)table.data(), table.size() * sizeof(SymbolCount));
    out.write(data.data(), data.size());
    if (!out.good())
    {
        return false;
    }

    FileHeader header;
    memcpy(header.magic, MAGIC, 4);
    header.version = VERSION;
    header.count = (int32_t)infos.size() + 1;
    out.seekp(0);
    out.write((char *)&header, sizeof(header));
    if (!out.good())
    {
        return false;
    }

    info.archive_id = h.archive_id;
    info.offset = offset;
    info.timestamp = now;
    info.created_by = user_id;
    info.original_size = h.original_size;
    info.stored_size = (int32_t)record_size(h);
    infos.push_back(info);
    return true;
}

void ArchiveStore::list(vector<ArchiveInfo> &out)
{
    unique_lock<mutex> guard(lock);
    out = infos;
}

bool ArchiveStore::read(int archive_id, string &text)
{
    unique_lock<mutex> guard(lock);
    if (archive_id < 1 || archive_id > (int)infos.size())
    {
        return false;
    }
    const ArchiveInfo &info = infos[archive_id - 1];

    ifstream in(file, ios::binary);
    if (!in.is_open())
    {
        return false;
    }
    in.seekg(info.offset);

    RecordHeader h;
    in.read((char *)&h, sizeof(h));
    if (!in.good() || h.archive_id != archive_id)
    {
        return false;
    }

    vector<SymbolCount> table(h.symbol_count);
    in.read((char *)table.data(), table.size() * sizeof(SymbolCount));
    string data(h.data_bytes, '\0');
    in.read(&data[0], data.size());
    if (!in.good())
    {
        return false;
    }
    return Huffman::decode(table, data, h.original_size, text);
}

int ArchiveStore::count()
{
    unique_lock<mutex> guard(lock);
    return (int)infos.size();
}
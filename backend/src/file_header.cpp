#include "file_header.h"
#include <cstring>
using namespace std;

bool write_header(ofstream &file, const char *magic, int32_t version, int32_t count)
{
    FileHeader h;
    memcpy(h.magic, magic, 4);
    h.version = version;
    h.count = count;
    file.write((char *)&h, sizeof(h));
    return file.good();
}

bool read_header(ifstream &file, const char *magic, int32_t version, int32_t &count)
{
    FileHeader h;
    file.read((char *)&h, sizeof(h));
    if (!file.good())
    {
        return false;
    }
    if (memcmp(h.magic, magic, 4) != 0 || h.version != version || h.count < 0)
    {
        return false;
    }
    count = h.count;
    return true;
}

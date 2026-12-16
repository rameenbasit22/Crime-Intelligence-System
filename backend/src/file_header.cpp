#include "file_header.h"
#include <cstring>

bool write_header(std::ofstream &file, const char *magic, int32_t version, int32_t count)
{
    FileHeader h;
    std::memcpy(h.magic, magic, 4);
    h.version = version;
    h.count = count;
    file.write((char *)&h, sizeof(h));
    return file.good();
}

bool read_header(std::ifstream &file, const char *magic, int32_t version, int32_t &count)
{
    FileHeader h;
    file.read((char *)&h, sizeof(h));
    if (!file.good())
    {
        return false;
    }
    if (std::memcmp(h.magic, magic, 4) != 0 || h.version != version || h.count < 0)
    {
        return false;
    }
    count = h.count;
    return true;
}

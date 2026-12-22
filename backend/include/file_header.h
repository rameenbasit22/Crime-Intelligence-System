#ifndef FILE_HEADER_H
#define FILE_HEADER_H
#include <cstdint>
#include <fstream>
using namespace std;

struct FileHeader
{
    char magic[4];
    int32_t version;
    int32_t count;
};

bool write_header(ofstream &file, const char *magic, int32_t version, int32_t count);
bool read_header(ifstream &file, const char *magic, int32_t version, int32_t &count);
#endif

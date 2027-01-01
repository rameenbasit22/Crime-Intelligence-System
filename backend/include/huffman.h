#ifndef HUFFMAN_H
#define HUFFMAN_H
#include <cstdint>
#include <string>
#include <vector>
using namespace std;

struct SymbolCount
{
    int32_t symbol;
    int32_t count;
};

class Huffman
{
public:
    static bool encode(const string &text, vector<SymbolCount> &table, string &data);
    static bool decode(const vector<SymbolCount> &table, const string &data, int original_size, string &text);
};
#endif

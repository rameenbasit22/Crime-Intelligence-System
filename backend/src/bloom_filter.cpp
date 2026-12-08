#include "bloom_filter.h"

BloomFilter::BloomFilter()
{
    for (int i = 0; i < SIZE; i++)
    {
        bits[i] = 0;
    }
}
int BloomFilter::hash1(int id)
{
    unsigned int val = static_cast<unsigned int>(id);
    return static_cast<int>(val % SIZE);
}
int BloomFilter::hash2(int id)
{
    unsigned int val = static_cast<unsigned int>(id);
    val = (val * 31 + 7) % SIZE;
    return static_cast<int>(val);
}
int BloomFilter::hash3(int id)
{
    unsigned int val = static_cast<unsigned int>(id);
    val = (val * 17 + 13) % SIZE;
    return static_cast<int>(val);
}
void BloomFilter::add(int id)
{
    int idx1 = hash1(id);
    int idx2 = hash2(id);
    int idx3 = hash3(id);

    bits[idx1] = 1;
    bits[idx2] = 1;
    bits[idx3] = 1;
}
bool BloomFilter::contain(int id)
{
    int idx1 = hash1(id);
    int idx2 = hash2(id);
    int idx3 = hash3(id);
    if (bits[idx1] == 1 && bits[idx2] == 1 && bits[idx3] == 1)
    {
        return true;
    }
    return false;
}
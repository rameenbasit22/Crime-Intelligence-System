#ifndef BLOOM_FILTER_H
#define BLOOM_FILTER_H

class BloomFilter
{
private:
    static const int SIZE = 1000;
    unsigned char bits[SIZE];
    int hash1(int id);
    int hash2(int id);
    int hash3(int id);

public:
    BloomFilter();
    void add(int id);
    bool contain(int id);
};
#endif

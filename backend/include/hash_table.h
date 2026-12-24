#ifndef HASH_TABLE_H
#define HASH_TABLE_H
#include <string>
#include <vector>
using namespace std;

struct HashNode
{
    string key;
    int value;
    HashNode *next;
};

class HashTable
{
public:
    HashTable(int start_buckets = 16);
    ~HashTable();
    HashTable(const HashTable &other) = delete;
    HashTable &operator=(const HashTable &other) = delete;

    void insert(const string &key, int value);
    bool find(const string &key, int &value) const;
    bool remove(const string &key);
    int size() const;
    int bucket_count() const;

private:
    vector<HashNode *> buckets;
    int count;

    int bucket_of(const string &key, int total_buckets) const;
    void rehash();
};
#endif

#include "hash_table.h"
using namespace std;

HashTable::HashTable(int start_buckets)
{
    if (start_buckets < 2)
    {
        start_buckets = 2;
    }
    buckets.assign(start_buckets, nullptr);
    count = 0;
}

HashTable::~HashTable()
{
    for (size_t i = 0; i < buckets.size(); i++)
    {
        HashNode *node = buckets[i];
        while (node != nullptr)
        {
            HashNode *next = node->next;
            delete node;
            node = next;
        }
    }
}

int HashTable::bucket_of(const string &key, int total_buckets) const
{
    unsigned long long h = 0;
    for (size_t i = 0; i < key.size(); i++)
    {
        h = h * 31 + (unsigned char)key[i];
    }
    return (int)(h % total_buckets);
}

void HashTable::insert(const string &key, int value)
{
    int b = bucket_of(key, buckets.size());
    HashNode *node = buckets[b];
    while (node != nullptr)
    {
        if (node->key == key)
        {
            node->value = value;
            return;
        }
        node = node->next;
    }

    HashNode *fresh = new HashNode;
    fresh->key = key;
    fresh->value = value;
    fresh->next = buckets[b];
    buckets[b] = fresh;
    count++;

    if (count * 4 > (int)buckets.size() * 3)
    {
        rehash();
    }
}

bool HashTable::find(const string &key, int &value) const
{
    int b = bucket_of(key, buckets.size());
    HashNode *node = buckets[b];
    while (node != nullptr)
    {
        if (node->key == key)
        {
            value = node->value;
            return true;
        }
        node = node->next;
    }
    return false;
}

bool HashTable::remove(const string &key)
{
    int b = bucket_of(key, buckets.size());
    HashNode *node = buckets[b];
    HashNode *previous = nullptr;
    while (node != nullptr)
    {
        if (node->key == key)
        {
            if (previous == nullptr)
            {
                buckets[b] = node->next;
            }
            else
            {
                previous->next = node->next;
            }
            delete node;
            count--;
            return true;
        }
        previous = node;
        node = node->next;
    }
    return false;
}

int HashTable::size() const
{
    return count;
}

int HashTable::bucket_count() const
{
    return buckets.size();
}

void HashTable::rehash()
{
    int new_total = buckets.size() * 2;
    vector<HashNode *> bigger(new_total, nullptr);

    for (size_t i = 0; i < buckets.size(); i++)
    {
        HashNode *node = buckets[i];
        while (node != nullptr)
        {
            HashNode *next = node->next;
            int b = bucket_of(node->key, new_total);
            node->next = bigger[b];
            bigger[b] = node;
            node = next;
        }
    }
    buckets = bigger;
}

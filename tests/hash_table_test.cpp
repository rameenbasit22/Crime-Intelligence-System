#include "hash_table.h"
#include <iostream>
using namespace std;

int main()
{
    int failed = 0;
    HashTable table(2);
    int value = -1;

    if (table.find("nobody", value))
    {
        cout << "find on empty table failed" << endl;
        failed++;
    }

    table.insert("admin", 0);
    table.insert("rameen", 1);
    table.insert("hafsa", 2);

    if (!table.find("rameen", value) || value != 1)
    {
        cout << "find existing key failed" << endl;
        failed++;
    }

    table.insert("rameen", 7);
    if (!table.find("rameen", value) || value != 7 || table.size() != 3)
    {
        cout << "duplicate key update failed" << endl;
        failed++;
    }

    if (!table.remove("hafsa") || table.find("hafsa", value) || table.size() != 2)
    {
        cout << "remove failed" << endl;
        failed++;
    }

    if (table.remove("hafsa"))
    {
        cout << "remove missing key failed" << endl;
        failed++;
    }

    int start_buckets = table.bucket_count();
    for (int i = 0; i < 1000; i++)
    {
        table.insert("user" + to_string(i), i);
    }

    if (table.bucket_count() <= start_buckets)
    {
        cout << "rehash did not grow the table" << endl;
        failed++;
    }

    bool all_found = true;
    for (int i = 0; i < 1000; i++)
    {
        if (!table.find("user" + to_string(i), value) || value != i)
        {
            all_found = false;
        }
    }
    if (!all_found || table.size() != 1002)
    {
        cout << "keys lost after rehash failed" << endl;
        failed++;
    }

    if (!table.find("admin", value) || value != 0)
    {
        cout << "old key lost after rehash failed" << endl;
        failed++;
    }

    if (failed == 0)
    {
        cout << "all hash table tests passed" << endl;
    }
    return failed;
}

#include <iostream>
#include "bloom_filter.h"
using namespace std;

int main()
{
    BloomFilter filter;
    filter.add(101);
    filter.add(102);
    filter.add(103);
    if (filter.contain(101))
    {
        cout << "Case 101 might exist." << endl;
    }
    else
    {
        cout << "Case 101 does not exist." << endl;
    }
    if (filter.contain(102))
    {
        cout << "Case 102 might exist." << endl;
    }
    else
    {
        cout << "Case 102 does not exist." << endl;
    }
    if (filter.contain(999))
    {
        cout << "Case 999 might exist." << endl;
    }
    else
    {
        cout << "Case 999 does not exist." << endl;
    }
    return 0;
}
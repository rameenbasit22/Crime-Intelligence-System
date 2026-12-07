#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H
#include "crime.h"
class DynamicArray
{
private:
    CrimeCase *data;
    int size;
    int capacity;
    void resize();

public:
    DynamicArray();
    ~DynamicArray();
    void add(CrimeCase crime);
    CrimeCase get(int index);
    int get_size();
    void sort(int choice);
};
#endif
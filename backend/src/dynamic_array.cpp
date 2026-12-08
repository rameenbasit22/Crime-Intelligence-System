#include "dynamic_array.h"
#include "merge_sort.h"

DynamicArray::DynamicArray()
{
    size = 0;
    capacity = 2;
    data = new CrimeCase[capacity];
}
DynamicArray::~DynamicArray()
{
    delete[] data;
}
void DynamicArray::resize()
{
    capacity = capacity * 2;
    CrimeCase *data2 = new CrimeCase[capacity];
    for (int i = 0; i < size; i++)
    {
        data2[i] = data[i];
    }
    delete[] data;
    data = data2;
}
void DynamicArray::add(CrimeCase crime)
{
    if (size == capacity)
    {
        resize();
    }
    data[size] = crime;
    size++;
}
CrimeCase DynamicArray::get(int idx)
{
    if (idx < 0 || idx >= size)
    {
        return CrimeCase{};
    }
    return data[idx];
}
void DynamicArray::update(int idx, CrimeCase crime)
{
    if (idx < 0 || idx >= size)
    {
        return;
    }
    data[idx] = crime;
}
int DynamicArray::get_size()
{
    return size;
}
void DynamicArray::sort(int choice)
{
    if (choice < SORT_BY_ID || choice > SORT_BY_PRIORITY)
    {
        return;
    }
    if (size > 1)
    {
        merge_sort(data, 0, size - 1, choice);
    }
}
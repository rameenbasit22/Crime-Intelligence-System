#include "dynamic_array.h"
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
    CrimeCase *arr2 = new CrimeCase[capacity];
    for (int i = 0; i < size; i++)
    {
        arr2[i] = data[i];
    }

    delete[] data;
    data = arr2;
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
CrimeCase DynamicArray::get(int index)
{
    if (index < 0 || index >= size)
    {
        return CrimeCase{};
    }
    return data[index];
}
int DynamicArray::get_size()
{
    return size;
}
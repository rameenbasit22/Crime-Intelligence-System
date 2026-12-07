#ifndef MERGE_SORT_H
#define MERGE_SORT_H
#include "crime.h"
enum SortOption
{
    SORT_BY_ID = 1,
    SORT_BY_SEVERITY = 2,
    SORT_BY_PRIORITY = 3
};
void merge_sort(CrimeCase arr[], int left, int right, int choice);
#endif
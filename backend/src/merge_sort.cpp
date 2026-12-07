#include "merge_sort.h"
int get_value(CrimeCase crime, int choice)
{
    if (choice == SORT_BY_ID)
    {
        return crime.case_id;
    }
    else if (choice == SORT_BY_SEVERITY)
    {
        return crime.severity;
    }
    else
    {
        return crime.priority;
    }
}
void merge(CrimeCase arr[], int left, int mid, int right, int choice)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;
    CrimeCase *left_arr = new CrimeCase[n1];
    CrimeCase *right_arr = new CrimeCase[n2];
    for (int i = 0; i < n1; i++)
    {
        left_arr[i] = arr[left + i];
    }
    for (int i = 0; i < n2; i++)
    {
        right_arr[i] = arr[mid + 1 + i];
    }
    int i = 0;
    int j = 0;
    int k = left;
    while (i < n1 && j < n2)
    {
        if (get_value(left_arr[i], choice) <= get_value(right_arr[j], choice))
        {
            arr[k] = left_arr[i];
            i++;
        }
        else
        {
            arr[k] = right_arr[j];
            j++;
        }
        k++;
    }
    while (i < n1)
    {
        arr[k] = left_arr[i];
        i++;
        k++;
    }
    while (j < n2)
    {
        arr[k] = right_arr[j];
        j++;
        k++;
    }
    delete[] left_arr;
    delete[] right_arr;
}
void merge_sort(CrimeCase arr[], int left, int right, int choice)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;
        merge_sort(arr, left, mid, choice);
        merge_sort(arr, mid + 1, right, choice);
        merge(arr, left, mid, right, choice);
    }
}
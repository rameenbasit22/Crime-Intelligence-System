#include <iostream>
#include <cstring>
#include "dynamic_array.h"
#include "merge_sort.h"
using namespace std;
int main()
{
    DynamicArray crimes;
    CrimeCase c1{};
    c1.case_id = 103;
    c1.severity = 7;
    c1.priority = 2;
    strcpy(c1.date, "2026-03-15");

    CrimeCase c2{};
    c2.case_id = 101;
    c2.severity = 9;
    c2.priority = 3;
    strcpy(c2.date, "2026-01-10");

    CrimeCase c3{};
    c3.case_id = 102;
    c3.severity = 4;
    c3.priority = 1;
    strcpy(c3.date, "2026-02-20");

    crimes.add(c1);
    crimes.add(c2);
    crimes.add(c3);

    cout << "Testing Merge Sort..." << endl;
    crimes.sort(SORT_BY_ID);
    cout << endl << "Sorting by Case ID:" << endl;
    for (int i = 0; i < crimes.get_size(); i++)
        {
            cout << crimes.get(i).case_id << " ";
        }
    if (crimes.get(0).case_id != 101 || crimes.get(1).case_id != 102 || crimes.get(2).case_id != 103)
    {
        cout << endl << "Case ID sorting failed!" << endl;
        return 1;
    }

    crimes.sort(SORT_BY_SEVERITY);
    cout << endl << endl << "Sorting by Severity:" << endl;
    for (int i = 0; i < crimes.get_size(); i++)
        {
            cout << crimes.get(i).severity << " ";
        }
    if (crimes.get(0).severity != 4 ||
        crimes.get(1).severity != 7 ||
        crimes.get(2).severity != 9)
    {
        cout << endl << "Severity sorting failed!" << endl;
        return 1;
    }

    crimes.sort(SORT_BY_PRIORITY);
    cout << endl << endl << "Sorting by Priority:" << endl;
    for (int i = 0; i < crimes.get_size(); i++)
        {
            cout << crimes.get(i).priority << " ";
        }
    if (crimes.get(0).priority != 1 ||
        crimes.get(1).priority != 2 ||
        crimes.get(2).priority != 3)
    {
        cout << endl << "Priority sorting failed!" << endl;
        return 1;
    }

    crimes.sort(SORT_BY_DATE);
    cout << endl << endl << "Sorting by Date:" << endl;
    for (int i = 0; i < crimes.get_size(); i++)
        {
            cout << crimes.get(i).date << " ";
        }
    if (strcmp(crimes.get(0).date, "2026-01-10") != 0 ||
        strcmp(crimes.get(1).date, "2026-02-20") != 0 ||
        strcmp(crimes.get(2).date, "2026-03-15") != 0)
    {
        cout << endl << "Date sorting failed!" << endl;
        return 1;
    }
    cout << endl << endl << "All Merge Sort tests passed!" << endl;
    return 0;
}
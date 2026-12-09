#include <iostream>
#include <cstring>
#include "crime_manager.h"
#include "merge_sort.h"
using namespace std;

CrimeCase create_case(int id, const char *type, int severity, int priority)
{
    CrimeCase crime{};
    crime.case_id = id;
    strncpy(crime.crime_type, type, sizeof(crime.crime_type) - 1);
    strncpy(crime.location, "Lahore", sizeof(crime.location) - 1);
    strncpy(crime.date, "2026-12-08", sizeof(crime.date) - 1);
    strncpy(crime.description, "Crime case test record", sizeof(crime.description) - 1);

    crime.severity = severity;
    crime.priority = priority;
    crime.active = 1;
    return crime;
}
int main()
{
    CrimeManager manager;
    manager.add_case(create_case(103, "Theft", 5, 2));
    manager.add_case(create_case(101, "Robbery", 9, 1));
    manager.add_case(create_case(102, "Fraud", 7, 3));
    cout << "Total cases: " << manager.get_case_ct() << endl;

    CrimeCase found = manager.search_case(101);
    if (found.case_id == 101)
    {
        cout << "AVL and Bloom Filter search: Case found." << endl;
    }

    CrimeCase bst_found = manager.search_case_bst(102);
    if (bst_found.case_id == 102)
    {
        cout << "BST search: Case found." << endl;
    }

    CrimeCase missing = manager.search_case(999);
    if (missing.case_id == 0)
    {
        cout << "Missing case search: Case not found." << endl;
    }

    manager.sort_cases(SORT_BY_ID);
    cout << "Cases sorted by ID: ";
    for (int i = 0; i < manager.get_case_ct(); i++)
    {
        cout << manager.get_case(i).case_id << " ";
    }
    cout << endl;

    manager.sort_cases(SORT_BY_SEVERITY);
    cout << "Cases sorted by severity: ";
    for (int i = 0; i < manager.get_case_ct(); i++)
    {
        cout << manager.get_case(i).severity << " ";
    }
    cout << endl;

    manager.sort_cases(SORT_BY_PRIORITY);
    cout << "Cases sorted by priority: ";
    for (int i = 0; i < manager.get_case_ct(); i++)
    {
        cout << manager.get_case(i).priority << " ";
    }
    cout << endl;

    bool dup_added = manager.add_case(create_case(101, "Robbery", 9, 1));
    if (dup_added)
    {
        cout << "Duplicate case added: Yes" << endl;
    }
    else
    {
        cout << "Duplicate case added: No" << endl;
    }

    cout << "Final case count: " << manager.get_case_ct() << endl;
    return 0;
}

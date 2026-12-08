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
    manager.add_case(create_case(101, "Robbery", 9, 1));
    manager.add_case(create_case(102, "Fraud", 7, 3));
    manager.add_case(create_case(103, "Theft", 5, 2));

    cout << "Initial active cases: "<< manager.get_active_case_ct() << endl;
    bool update = manager.update_case(102,create_case(102, "Cybercrime", 10, 1));
    if (update)
    {
        cout << "Case 102 updated successfully." << endl;
    }
    CrimeCase found = manager.search_case(102);
    cout << "Updated crime type: " << found.crime_type << endl;
    cout << "Updated severity: " << found.severity << endl;
    bool deleted = manager.delete_case(103);
    if (deleted)
    {
        cout << "Case 103 deleted successfully." << endl;
    }
    CrimeCase deleted_case = manager.search_case(103);
    if (deleted_case.case_id == 0)
    {
        cout << "Deleted case search: Case not found." << endl;
    }
    cout << "Total stored cases: "<< manager.get_case_ct() << endl;
    cout << "Active cases: "<< manager.get_active_case_ct() << endl;
    return 0;
}
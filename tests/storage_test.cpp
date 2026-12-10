#include <iostream>
#include <cstring>
#include "storage.h"
using namespace std;

CrimeCase create_case(int id, const char *type, int severity, int priority)
{
    CrimeCase crime{};
    crime.case_id = id;
    strncpy(crime.crime_type, type, sizeof(crime.crime_type) - 1);
    strncpy(crime.location, "Lahore", sizeof(crime.location) - 1);
    strncpy(crime.date, "2026-12-10", sizeof(crime.date) - 1);
    strncpy(crime.description, "Binary storage test", sizeof(crime.description) - 1);
    crime.severity = severity;
    crime.priority = priority;
    crime.active = 1;
    return crime;
}
int main()
{
    CrimeManager manager;
    manager.add_case(create_case(101, "Robbery", 9, 1));
    manager.add_case(create_case(102, "Fraud", 7, 2));

    manager.delete_case(102);

    if (Storage::save_cases(manager, "backend/data/cases.bin"))
    {
        cout << "Cases saved successfully." << endl;
    }
    else
    {
        cout << "Saving failed." << endl;
        return 1;
    }

    CrimeManager loaded_manager;
    if (Storage::load_cases(loaded_manager, "backend/data/cases.bin"))
    {
        cout << "Cases loaded successfully." << endl;
    }
    else
    {
        cout << "Loading failed." << endl;
        return 1;
    }

    cout << "Total loaded cases: "<< loaded_manager.get_case_ct() << endl;
    cout << "Active loaded cases: "<< loaded_manager.get_active_case_ct() << endl;
    CrimeCase found = loaded_manager.search_case(101);
    cout << "Loaded case 101: " << found.crime_type << endl;
    cout << "Loaded severity: " << found.severity << endl;

    CrimeCase deleted = loaded_manager.search_case(102);
    if (deleted.case_id == 0)
    {
        cout << "Deleted case 102 remains inactive." << endl;
    }
    return 0;
}
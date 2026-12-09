#include <iostream>
#include <cstring>
#include "suspect_manager.h"
using namespace std;

Suspect create_suspect(int id, const char *name, const char *age)
{
    Suspect suspect{};
    suspect.suspect_id = id;
    strncpy(suspect.name, name, sizeof(suspect.name) - 1);
    strncpy(suspect.age, age, sizeof(suspect.age) - 1);
    strncpy(suspect.gender, "Unknown", sizeof(suspect.gender) - 1);
    strncpy(suspect.address, "Lahore", sizeof(suspect.address) - 1);
    strncpy(suspect.description, "Suspect test record",sizeof(suspect.description) - 1);
    suspect.active = 1;
    return suspect;
}
int main()
{
    SuspectManager manager;
    manager.add_suspect(create_suspect(201, "Ali", "25"));
    manager.add_suspect(create_suspect(202, "Ahmed", "30"));
    manager.add_suspect(create_suspect(203, "Sara", "27"));
    cout << "Total suspects: "<< manager.get_suspect_ct() << endl;
    cout << "Active suspects: "<< manager.get_active_suspect_ct() << endl;
    Suspect found = manager.search_suspect(201);
    if (found.suspect_id == 201)
    {
        cout << "Suspect search: Found " << found.name << endl;
    }
    bool updated = manager.update_suspect(202,create_suspect(202, "Ahmed Khan", "31"));
    if (updated)
    {
        cout << "Suspect 202 updated successfully." << endl;
    }
    found = manager.search_suspect(202);
    cout << "Updated name: " << found.name << endl;
    cout << "Updated age: " << found.age << endl;
    bool deleted = manager.delete_suspect(203);
    if (deleted)
    {
        cout << "Suspect 203 deleted successfully." << endl;
    }
    found = manager.search_suspect(203);
    if (found.suspect_id == 0)
    {
        cout << "Deleted suspect search: Not found." << endl;
    }
    bool duplicate = manager.add_suspect(create_suspect(201, "Ali", "25"));
    if (!duplicate)
    {
        cout << "Duplicate suspect rejected." << endl;
    }
    cout << "Final total suspects: "<< manager.get_suspect_ct() << endl;
    cout << "Final active suspects: "<< manager.get_active_suspect_ct() << endl;
    return 0;
}
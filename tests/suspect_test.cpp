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
    strncpy(suspect.description, "Test suspect", sizeof(suspect.description) - 1);
    return suspect;
}
int main()
{
    SuspectManager manager;
    manager.add_suspect(create_suspect(1, "Ali", "25"));
    manager.add_suspect(create_suspect(2, "Ahmed", "30"));
    manager.add_suspect(create_suspect(3, "Usman", "28"));
    cout << "Initial suspect count: " << manager.get_active_suspect_ct() << endl;

    Suspect updated = create_suspect(2, "Ahmed Khan", "32");
    if (manager.update_suspect(2, updated))
       {
          cout << "Suspect 2 updated successfully." << endl;
       } 
    cout << "Updated suspect name: "<< manager.search_suspect(2).name << endl;

    if (manager.delete_suspect(3))
     {
        cout << "Suspect 3 deleted successfully." << endl;
     }
    
    Suspect missing = manager.search_suspect(3);
    if (missing.suspect_id == 0)
       {
          cout << "Deleted suspect search: Suspect not found." << endl;
       } 

    cout << "Total stored suspects: " << manager.get_suspect_ct() << endl;
    cout << "Active suspect count: " << manager.get_active_suspect_ct() << endl;
    return 0;
}
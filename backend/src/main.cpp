#include <iostream>
#include <cstring>
#include <limits>
#include "crime_manager.h"
#include "storage.h"
#include "merge_sort.h"
using namespace std;

CrimeCase input_case(int id)
{
    CrimeCase crime{};
    crime.case_id = id;
    cout << "Enter crime type: ";
    cin.getline(crime.crime_type, sizeof(crime.crime_type));

    cout << "Enter location: ";
    cin.getline(crime.location, sizeof(crime.location));

    cout << "Enter date: ";
    cin.getline(crime.date, sizeof(crime.date));

    cout << "Enter description: ";
    cin.getline(crime.description, sizeof(crime.description));

    cout << "Enter severity (1-10): ";
    cin >> crime.severity;

    cout << "Enter priority: ";
    cin >> crime.priority;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    crime.active = 1;
    return crime;
}
void display_case(CrimeCase crime)
{
    cout <<endl<< "Case ID: " << crime.case_id << endl;
    cout << "Crime Type: " << crime.crime_type << endl;
    cout << "Location: " << crime.location << endl;
    cout << "Date: " << crime.date << endl;
    cout << "Description: " << crime.description << endl;
    cout << "Severity: " << crime.severity << endl;
    cout << "Priority: " << crime.priority << endl;
}
int main()
{
    CrimeManager manager;
    const char *filename = "backend/data/cases.bin";
    cout << "===== Crime Intelligence System =====" << endl;
    if (Storage::load_cases(manager, filename))
    {
        cout << "Existing cases loaded successfully." << endl;
    }
    else
    {
        cout << "No existing cases loaded. Starting with an empty system." << endl;
    }

    int choice;
    do
    {
        cout <<endl<< "===== MAIN MENU =====" << endl;
        cout << "1. Add Case" << endl;
        cout << "2. Search Case" << endl;
        cout << "3. Update Case" << endl;
        cout << "4. Delete Case" << endl;
        cout << "5. View All Cases" << endl;
        cout << "6. Sort Cases" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1)
        {
            int id;
            cout << "Enter case ID: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            CrimeCase crime = input_case(id);
            if (manager.add_case(crime))
            {
                Storage::save_cases(manager, filename);
                cout << "Case added and saved successfully." << endl;
            }
            else
            {
                cout << "Case could not be added. ID may already exist." << endl;
            }
        }
        else if (choice == 2)
        {
            int id;
            cout << "Enter case ID: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            CrimeCase crime = manager.search_case(id);
            if (crime.case_id != 0)
            {
                display_case(crime);
            }
            else
            {
                cout << "Case not found." << endl;
            }
        }
        else if (choice == 3)
        {
            int id;
            cout << "Enter case ID to update: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            CrimeCase existing = manager.search_case(id);
            if (existing.case_id == 0)
            {
                cout << "Case not found." << endl;
            }
            else
            {
                cout << "Enter updated case details:" << endl;
                CrimeCase updated = input_case(id);
                if (manager.update_case(id, updated))
                {
                    Storage::save_cases(manager, filename);
                    cout << "Case updated and saved successfully." << endl;
                }
                else
                {
                    cout << "Case update failed." << endl;
                }
            }
        }
        else if (choice == 4)
        {
            int id;
            cout << "Enter case ID to delete: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (manager.delete_case(id))
            {
                Storage::save_cases(manager, filename);
                cout << "Case deleted and saved successfully." << endl;
            }
            else
            {
                cout << "Case not found." << endl;
            }
        }
        else if (choice == 5)
        {
            if (manager.get_active_case_ct() == 0)
            {
                cout << "No active cases available." << endl;
            }
            else
            {
                for (int i = 0; i < manager.get_case_ct(); i++)
                {
                    CrimeCase crime = manager.get_case(i);

                    if (crime.active == 1)
                    {
                        display_case(crime);
                    }
                }
            }
        }
        else if (choice == 6)
        {
            int sort_choice;
            cout << "1. Sort by ID" << endl;
            cout << "2. Sort by Severity" << endl;
            cout << "3. Sort by Priority" << endl;
            cout << "Enter sorting choice: ";
            cin >> sort_choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (sort_choice >= 1 && sort_choice <= 3)
            {
                manager.sort_cases(sort_choice);
                cout << "Cases sorted successfully." << endl;
            }
            else
            {
                cout << "Invalid sorting choice." << endl;
            }
        }
        else if (choice == 0)
        {
            cout << "Exiting Crime Intelligence System." << endl;
        }
        else
        {
            cout << "Invalid choice. Try again." << endl;
        }
    } while (choice != 0);
    return 0;
}
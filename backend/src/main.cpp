#include <iostream>
#include <limits>
#include "crime_manager.h"
#include "suspect_manager.h"
#include "evidence_manager.h"
#include "storage.h"
#include "relationship.h"
#include "dashboard.h"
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
    cout << endl << "Case ID: " << crime.case_id << endl;
    cout << "Crime Type: " << crime.crime_type << endl;
    cout << "Location: " << crime.location << endl;
    cout << "Date: " << crime.date << endl;
    cout << "Description: " << crime.description << endl;
    cout << "Severity: " << crime.severity << endl;
    cout << "Priority: " << crime.priority << endl;
}

Suspect input_suspect(int id)
{
    Suspect suspect{};
    suspect.suspect_id = id;

    cout << "Enter suspect name: ";
    cin.getline(suspect.name, sizeof(suspect.name));

    cout << "Enter age: ";
    cin.getline(suspect.age, sizeof(suspect.age));

    cout << "Enter gender: ";
    cin.getline(suspect.gender, sizeof(suspect.gender));

    cout << "Enter address: ";
    cin.getline(suspect.address, sizeof(suspect.address));

    cout << "Enter description: ";
    cin.getline(suspect.description, sizeof(suspect.description));

    suspect.active = 1;
    return suspect;
}

void display_suspect(Suspect suspect)
{
    cout << endl << "Suspect ID: " << suspect.suspect_id << endl;
    cout << "Name: " << suspect.name << endl;
    cout << "Age: " << suspect.age << endl;
    cout << "Gender: " << suspect.gender << endl;
    cout << "Address: " << suspect.address << endl;
    cout << "Description: " << suspect.description << endl;
}

Evidence input_evidence(int id)
{
    Evidence item{};
    item.evidence_id = id;

    cout << "Enter related case ID: ";
    cin >> item.case_id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter evidence type: ";
    cin.getline(item.evidence_type, sizeof(item.evidence_type));

    cout << "Enter description: ";
    cin.getline(item.description, sizeof(item.description));

    cout << "Enter date: ";
    cin.getline(item.date, sizeof(item.date));

    item.active = 1;
    return item;
}

void display_evidence(Evidence item)
{
    cout << endl << "Evidence ID: " << item.evidence_id << endl;
    cout << "Related Case ID: " << item.case_id << endl;
    cout << "Evidence Type: " << item.evidence_type << endl;
    cout << "Description: " << item.description << endl;
    cout << "Date: " << item.date << endl;
}

bool record_exists(
    NodeType type,
    int id,
    CrimeManager &crime_manager,
    SuspectManager &suspect_manager,
    EvidenceManager &evidence_manager
)
{
    if (type == SUSPECT_NODE)
    {
        return suspect_manager.search_suspect(id).suspect_id != 0;
    }

    if (type == CASE_NODE)
    {
        return crime_manager.search_case(id).case_id != 0;
    }

    if (type == EVIDENCE_NODE)
    {
        return evidence_manager.search_evidence(id).evidence_id != 0;
    }

    return false;
}

void display_node(GraphNode node)
{
    if (node.type == SUSPECT_NODE)
    {
        cout << "Suspect " << node.id;
    }
    else if (node.type == CASE_NODE)
    {
        cout << "Case " << node.id;
    }
    else if (node.type == EVIDENCE_NODE)
    {
        cout << "Evidence " << node.id;
    }
}
void update_case_index(CrimeManager &manager, const char *index_file)
{
    for (int i = 0; i < manager.get_case_ct(); i++)
    {
        CrimeCase crime = manager.get_case(i);
        long long position = 12 + (long long)i * 381;
        Storage::append_index(
            1, crime.case_id, position,
            crime.active == 1, index_file
        );
    }
}
void update_suspect_index(SuspectManager &manager, const char *index_file)
{
    for (int i = 0; i < manager.get_suspect_ct(); i++)
    {
        Suspect suspect = manager.get_suspect(i);
        long long position = 12 + (long long)i * 477;
        Storage::append_index(
            2, suspect.suspect_id, position,
            suspect.active == 1, index_file
        );
    }
}
void update_evidence_index(EvidenceManager &manager, const char *index_file)
{
    for (int i = 0; i < manager.get_evidence_ct(); i++)
    {
        Evidence item = manager.get_evidence(i);
        long long position = 12 + (long long)i * 313;
        Storage::append_index(
            3, item.evidence_id, position,
            item.active == 1, index_file
        );
    }
}
int main()
{
    CrimeManager crime_manager;
    SuspectManager suspect_manager;
    EvidenceManager evidence_manager;
    RelationshipManager relationship_manager;

    const char *case_file = "backend/data/cases.bin";
    const char *suspect_file = "backend/data/suspects.bin";
    const char *evidence_file = "backend/data/evidence.bin";
    const char *relationship_file = "backend/data/relationships.bin";
    const char *index_file = "backend/data/index.bin";
    cout << "===== Crime Intelligence System =====" << endl;

    if (Storage::load_cases(crime_manager, case_file))
    {
        cout << "Existing cases loaded successfully." << endl;
    }
    else
    {
        cout << "No existing cases loaded." << endl;
    }

    if (Storage::load_suspects(suspect_manager, suspect_file))
    {
        cout << "Existing suspects loaded successfully." << endl;
    }
    else
    {
        cout << "No existing suspects loaded." << endl;
    }

    if (Storage::load_evidence(evidence_manager, evidence_file))
    {
        cout << "Existing evidence loaded successfully." << endl;
    }
    else
    {
        cout << "No existing evidence loaded." << endl;
    }

    for (int i = 0; i < suspect_manager.get_suspect_ct(); i++)
    {
        Suspect suspect = suspect_manager.get_suspect(i);

        if (suspect.active == 1)
        {
            relationship_manager.add_suspect(suspect.suspect_id);
        }
    }

    for (int i = 0; i < crime_manager.get_case_ct(); i++)
    {
        CrimeCase crime = crime_manager.get_case(i);

        if (crime.active == 1)
        {
            relationship_manager.add_case(crime.case_id);
        }
    }

    for (int i = 0; i < evidence_manager.get_evidence_ct(); i++)
    {
        Evidence item = evidence_manager.get_evidence(i);

        if (item.active == 1)
        {
            relationship_manager.add_evidence(item.evidence_id);
        }
    }

    if (Storage::load_relationships(
    relationship_manager,
    crime_manager,
    suspect_manager,
    evidence_manager,
    relationship_file
))
    {
        cout << "Existing relationships loaded successfully." << endl;
    }
    else
    {
        cout << "No existing relationships loaded." << endl;
    }
    export_dashboard_data(
    crime_manager,
    suspect_manager,
    evidence_manager,
    relationship_manager
    );
    int choice;

    do
    {
        cout << endl << "===== MAIN MENU =====" << endl;

        cout << endl << "--- CASE MANAGEMENT ---" << endl;
        cout << "1. Add Case" << endl;
        cout << "2. Search Case" << endl;
        cout << "3. Update Case" << endl;
        cout << "4. Delete Case" << endl;
        cout << "5. View All Cases" << endl;
        cout << "6. Sort Cases" << endl;

        cout << endl << "--- SUSPECT MANAGEMENT ---" << endl;
        cout << "7. Add Suspect" << endl;
        cout << "8. Search Suspect" << endl;
        cout << "9. Update Suspect" << endl;
        cout << "10. Delete Suspect" << endl;
        cout << "11. View All Suspects" << endl;

        cout << endl << "--- EVIDENCE MANAGEMENT ---" << endl;
        cout << "12. Add Evidence" << endl;
        cout << "13. Search Evidence" << endl;
        cout << "14. Update Evidence" << endl;
        cout << "15. Delete Evidence" << endl;
        cout << "16. View All Evidence" << endl;

        cout << endl << "--- RELATIONSHIP NETWORK ---" << endl;
        cout << "17. Add Relationship" << endl;
        cout << "18. Find Connections (BFS)" << endl;
        cout << "19. Explore Connections (DFS)" << endl;
        cout << "20. Display Network Node Count" << endl;

        cout << endl << "0. Exit" << endl;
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

            if (crime_manager.add_case(crime))
            {
                relationship_manager.add_case(id);
                Storage::save_cases(crime_manager, case_file);
                update_case_index(crime_manager, index_file);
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

            CrimeCase crime = crime_manager.search_case(id);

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

            if (crime_manager.search_case(id).case_id == 0)
            {
                cout << "Case not found." << endl;
            }
            else
            {
                cout << "Enter updated case details:" << endl;
                CrimeCase updated = input_case(id);

                if (crime_manager.update_case(id, updated))
                {
                    Storage::save_cases(crime_manager, case_file);
                    update_case_index(crime_manager, index_file);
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

            if (crime_manager.delete_case(id))
            {
                Storage::save_cases(crime_manager, case_file);
                update_case_index(crime_manager, index_file);
                cout << "Case deleted and saved successfully." << endl;
            }
            else
            {
                cout << "Case not found." << endl;
            }
        }
        else if (choice == 5)
        {
            if (crime_manager.get_active_case_ct() == 0)
            {
                cout << "No active cases available." << endl;
            }
            else
            {
                for (int i = 0; i < crime_manager.get_case_ct(); i++)
                {
                    CrimeCase crime = crime_manager.get_case(i);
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
            cout << "4. Sort by Date" << endl;
            cout << "Enter sorting choice: ";

            cin >> sort_choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (sort_choice >= 1 && sort_choice <= 4)
            {
                crime_manager.sort_cases(sort_choice);
                cout << "Cases sorted successfully." << endl;
            }
            else
            {
                cout << "Invalid sorting choice." << endl;
            }
        }
        else if (choice == 7)
        {
            int id;

            cout << "Enter suspect ID: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            Suspect suspect = input_suspect(id);
            if (suspect_manager.add_suspect(suspect))
            {
                relationship_manager.add_suspect(id);
                Storage::save_suspects(suspect_manager, suspect_file);
                update_suspect_index(suspect_manager, index_file);
                cout << "Suspect added and saved successfully." << endl;
            }
            else
            {
                cout << "Suspect could not be added. ID may already exist." << endl;
            }
        }
        else if (choice == 8)
        {
            int id;

            cout << "Enter suspect ID: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            Suspect suspect = suspect_manager.search_suspect(id);
            if (suspect.suspect_id != 0)
            {
                display_suspect(suspect);
            }
            else
            {
                cout << "Suspect not found." << endl;
            }
        }
        else if (choice == 9)
        {
            int id;

            cout << "Enter suspect ID to update: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (suspect_manager.search_suspect(id).suspect_id == 0)
            {
                cout << "Suspect not found." << endl;
            }
            else
            {
                cout << "Enter updated suspect details:" << endl;
                Suspect updated = input_suspect(id);

                if (suspect_manager.update_suspect(id, updated))
                {
                    Storage::save_suspects(suspect_manager, suspect_file);
                    update_suspect_index(suspect_manager, index_file);
                    cout << "Suspect updated and saved successfully." << endl;
                }
                else
                {
                    cout << "Suspect update failed." << endl;
                }
            }
        }
        else if (choice == 10)
        {
            int id;

            cout << "Enter suspect ID to delete: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (suspect_manager.delete_suspect(id))
            {
                Storage::save_suspects(suspect_manager, suspect_file);
                update_suspect_index(suspect_manager, index_file);
                cout << "Suspect deleted and saved successfully." << endl;
            }
            else
            {
                cout << "Suspect not found." << endl;
            }
        }
        else if (choice == 11)
        {
            if (suspect_manager.get_active_suspect_ct() == 0)
            {
                cout << "No active suspects available." << endl;
            }
            else
            {
                for (int i = 0; i < suspect_manager.get_suspect_ct(); i++)
                {
                    Suspect suspect = suspect_manager.get_suspect(i);
                    if (suspect.active == 1)
                    {
                        display_suspect(suspect);
                    }
                }
            }
        }
        else if (choice == 12)
        {
            int id;

            cout << "Enter evidence ID: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            Evidence item = input_evidence(id);
            if (crime_manager.search_case(item.case_id).case_id == 0)
            {
                cout << "Related case does not exist or is inactive." << endl;
            }
            else if (evidence_manager.add_evidence(item))
            {
                relationship_manager.add_evidence(id);
                Storage::save_evidence(evidence_manager, evidence_file);
                update_evidence_index(evidence_manager, index_file);
                cout << "Evidence added and saved successfully." << endl;
            }
            else
            {
                cout << "Evidence could not be added. Check the IDs." << endl;
            }
        }
        else if (choice == 13)
        {
            int id;

            cout << "Enter evidence ID: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            Evidence item = evidence_manager.search_evidence(id);
            if (item.evidence_id != 0)
            {
                display_evidence(item);
            }
            else
            {
                cout << "Evidence not found." << endl;
            }
        }
        else if (choice == 14)
        {
            int id;

            cout << "Enter evidence ID to update: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (evidence_manager.search_evidence(id).evidence_id == 0)
            {
                cout << "Evidence not found." << endl;
            }
            else
            {
                cout << "Enter updated evidence details:" << endl;
                Evidence updated = input_evidence(id);

                if (crime_manager.search_case(updated.case_id).case_id == 0)
                {
                    cout << "Related case does not exist or is inactive." << endl;
                }
                else if (evidence_manager.update_evidence(id, updated))
                {
                    Storage::save_evidence(evidence_manager, evidence_file);
                    update_evidence_index(evidence_manager, index_file);
                    cout << "Evidence updated and saved successfully." << endl;
                }
                else
                {
                    cout << "Evidence update failed." << endl;
                }
            }
        }
        else if (choice == 15)
        {
            int id;

            cout << "Enter evidence ID to delete: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (evidence_manager.delete_evidence(id))
            {
                Storage::save_evidence(evidence_manager, evidence_file);
                update_evidence_index(evidence_manager, index_file);
                cout << "Evidence deleted and saved successfully." << endl;
            }
            else
            {
                cout << "Evidence not found." << endl;
            }
        }
        else if (choice == 16)
        {
            if (evidence_manager.get_active_evidence_ct() == 0)
            {
                cout << "No active evidence available." << endl;
            }
            else
            {
                for (int i = 0; i < evidence_manager.get_evidence_ct(); i++)
                {
                    Evidence item = evidence_manager.get_evidence(i);
                    if (item.active == 1)
                    {
                        display_evidence(item);
                    }
                }
            }
        }
        else if (choice == 17)
        {
            int type1, type2;
            int id1, id2;

            cout << "Select first record type:" << endl;
            cout << "1. Suspect" << endl;
            cout << "2. Case" << endl;
            cout << "3. Evidence" << endl;
            cout << "Enter choice: ";
            cin >> type1;

            cout << "Enter first record ID: ";
            cin >> id1;

            cout << endl << "Select second record type:" << endl;
            cout << "1. Suspect" << endl;
            cout << "2. Case" << endl;
            cout << "3. Evidence" << endl;
            cout << "Enter choice: ";
            cin >> type2;

            cout << "Enter second record ID: ";
            cin >> id2;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (type1 < 1 || type1 > 3 || type2 < 1 || type2 > 3)
            {
                cout << "Invalid record type." << endl;
            }
            else
            {
                NodeType first_type = (NodeType)type1;
                NodeType second_type = (NodeType)type2;

                if (!record_exists(first_type, id1, crime_manager,
                                   suspect_manager, evidence_manager) ||
                    !record_exists(second_type, id2, crime_manager,
                                   suspect_manager, evidence_manager))
                {
                    cout << "Both records must exist and be active." << endl;
                }
                else if (first_type == second_type && id1 == id2)
                {
                    cout << "A record cannot be connected to itself." << endl;
                }
                else
                {
                    int old_edge_ct = relationship_manager.get_edge_ct();

                    relationship_manager.add_relationship(
                        first_type, id1, second_type, id2
                    );

                    if (relationship_manager.get_edge_ct() > old_edge_ct)
                    {
                        if (Storage::save_relationships(
                            relationship_manager, relationship_file))
                        {
                            cout << "Relationship added and saved successfully." << endl;
                        }
                        else
                        {
                            cout << "Relationship added, but saving failed." << endl;
                        }
                    }
                    else
                    {
                        cout << "Relationship already exists or network is full." << endl;
                    }
                }
            }
        }
        else if (choice == 18 || choice == 19)
        {
            int type, id;
            GraphNode res[100];

            cout << "Select starting record type:" << endl;
            cout << "1. Suspect" << endl;
            cout << "2. Case" << endl;
            cout << "3. Evidence" << endl;
            cout << "Enter choice: ";
            cin >> type;

            cout << "Enter starting record ID: ";
            cin >> id;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (type < 1 || type > 3)
            {
                cout << "Invalid record type." << endl;
            }
            else
            {
                NodeType start_type = (NodeType)type;

                if (!record_exists(start_type, id, crime_manager,
                                   suspect_manager, evidence_manager))
                {
                    cout << "Record not found or inactive." << endl;
                }
                else
                {
                    int ct;

                    if (choice == 18)
                    {
                        ct = relationship_manager.find_connections(
                            start_type, id, res, 100
                        );
                    }
                    else
                    {
                        ct = relationship_manager.explore_connections(
                            start_type, id, res, 100
                        );
                    }

                    if (ct == 0)
                    {
                        cout << "No connections found." << endl;
                    }
                    else
                    {
                        if (choice == 18)
                        {
                            cout << "BFS connections: ";
                        }
                        else
                        {
                            cout << "DFS connections: ";
                        }

                        for (int i = 0; i < ct; i++)
                        {
                            display_node(res[i]);
                            cout << "  ";
                        }

                        cout << endl;
                    }
                }
            }
        }
        else if (choice == 20)
        {
            cout << "Total records in network: "
                 << relationship_manager.get_node_ct() << endl;
        }
        else if (choice == 0)
        {
            cout << "Exiting Crime Intelligence System." << endl;
        }
        else
        {
            cout << "Invalid choice. Try again." << endl;
        }
        export_dashboard_data(
            crime_manager,
            suspect_manager,
            evidence_manager,
            relationship_manager
        );

    } while (choice != 0);
    return 0;
}
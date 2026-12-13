#include <iostream>
#include "storage.h"
#include "relationship.h"
using namespace std;

int main()
{
    CrimeManager crime_manager;
    SuspectManager suspect_manager;
    EvidenceManager evidence_manager;
    RelationshipManager manager;

    Suspect suspect1{};
    suspect1.suspect_id = 101;
    suspect1.active = 1;

    Suspect suspect2{};
    suspect2.suspect_id = 102;
    suspect2.active = 1;

    CrimeCase crime{};
    crime.case_id = 201;
    crime.active = 1;

    Evidence evidence{};
    evidence.evidence_id = 301;
    evidence.case_id = 201;
    evidence.active = 1;

    if (!suspect_manager.add_suspect(suspect1) ||
        !suspect_manager.add_suspect(suspect2) ||
        !crime_manager.add_case(crime) ||
        !evidence_manager.add_evidence(evidence))
    {
        cout << "Record creation failed." << endl;
        return 1;
    }

    manager.add_suspect(101);
    manager.add_suspect(102);
    manager.add_case(201);
    manager.add_evidence(301);

    manager.add_relationship(SUSPECT_NODE, 101, SUSPECT_NODE, 102);
    manager.add_relationship(SUSPECT_NODE, 101, CASE_NODE, 201);
    manager.add_relationship(CASE_NODE, 201, EVIDENCE_NODE, 301);

    if (!Storage::save_relationships(
        manager,
        "backend/data/relationships.bin"))
    {
        cout << "Saving failed." << endl;
        return 1;
    }
    cout << "Relationships saved successfully." << endl;

    RelationshipManager loaded_manager;
    if (!Storage::load_relationships(
        loaded_manager,
        crime_manager,
        suspect_manager,
        evidence_manager,
        "backend/data/relationships.bin"))
    {
        cout << "Loading failed." << endl;
        return 1;
    }
    cout << "Relationships loaded successfully." << endl;
    GraphNode res[100];
    int ct = loaded_manager.find_connections(
        SUSPECT_NODE,
        101,
        res,
        100
    );
    cout << "BFS after loading: ";
    for (int i = 0; i < ct; i++)
    {
        cout << res[i].id << " ";
    }
    cout << endl<< "Total nodes after loading: "<< loaded_manager.get_node_ct() << endl;
    cout << "Total relationships after loading: "<< loaded_manager.get_edge_ct() << endl;

    if (loaded_manager.get_edge_ct() != 3)
    {
        cout << "Relationship storage test failed." << endl;
        return 1;
    }
    cout << "Relationship storage test passed!" << endl;
    return 0;
}
#include <iostream>
#include "storage.h"
#include "relationship.h"
using namespace std;

int main()
{
    RelationshipManager manager;
    manager.add_suspect(101);
    manager.add_suspect(102);
    manager.add_case(201);
    manager.add_evidence(301);

    manager.add_relationship(SUSPECT_NODE, 101, SUSPECT_NODE, 102);
    manager.add_relationship(SUSPECT_NODE, 101, CASE_NODE, 201);
    manager.add_relationship(CASE_NODE, 201, EVIDENCE_NODE, 301);

    if (Storage::save_relationships(manager, "backend/data/relationships.bin"))
    {
        cout << "Relationships saved successfully." << endl;
    }
    else
    {
        cout << "Saving failed." << endl;
        return 1;
    }

    RelationshipManager loaded_manager;
    loaded_manager.add_suspect(101);
    loaded_manager.add_suspect(102);
    loaded_manager.add_case(201);
    loaded_manager.add_evidence(301);

    if (Storage::load_relationships(loaded_manager, "backend/data/relationships.bin"))
    {
        cout << "Relationships loaded successfully." << endl;
    }
    else
    {
        cout << "Loading failed." << endl;
        return 1;
    }

    GraphNode res[100];
    int ct = loaded_manager.find_connections(SUSPECT_NODE, 101, res, 100);
    cout << "BFS after loading: ";
    for (int i = 0; i < ct; i++)
    {
        cout << res[i].id << " ";
    }
    cout << endl<< "Total nodes after loading: " << loaded_manager.get_node_ct() << endl;
    cout << "Total relationships after loading: " << loaded_manager.get_edge_ct() << endl;
    return 0;
}
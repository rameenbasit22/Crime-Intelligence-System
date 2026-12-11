#include <iostream>
#include "relationship.h"
using namespace std;

int main()
{
    RelationshipManager manager;
    manager.add_suspect(101);
    manager.add_suspect(102);
    manager.add_suspect(103);
    manager.add_case(201);
    manager.add_evidence(301);

    manager.add_relationship(SUSPECT_NODE, 101, SUSPECT_NODE, 102);
    manager.add_relationship(SUSPECT_NODE, 101, SUSPECT_NODE, 103);
    manager.add_relationship(SUSPECT_NODE, 102, CASE_NODE, 201);
    manager.add_relationship(CASE_NODE, 201, EVIDENCE_NODE, 301);

    cout << "Total nodes in network: " << manager.get_node_ct() << endl;
    cout << "Total relationships: " << manager.get_edge_ct() << endl;
    GraphNode res[100];
    int bfs_ct = manager.find_connections(SUSPECT_NODE, 101, res, 100);
    cout << "BFS connections: ";
    for (int i = 0; i < bfs_ct; i++)
    {
        cout << res[i].id << " ";
    }
    cout << endl;
    int dfs_ct = manager.explore_connections(SUSPECT_NODE, 101, res, 100);

    cout << "DFS connections: ";
    for (int i = 0; i < dfs_ct; i++)
    {
        cout << res[i].id << " ";
    }
    cout << endl;
    return 0;
}
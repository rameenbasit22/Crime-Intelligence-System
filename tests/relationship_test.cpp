#include <iostream>
#include "relationship.h"
using namespace std;

int main()
{
    RelationshipManager manager;
    manager.add_suspect(101);
    manager.add_suspect(102);
    manager.add_suspect(103);
    manager.add_suspect(201);
    manager.add_suspect(202);

    manager.add_relationship(101, 102);
    manager.add_relationship(101, 103);
    manager.add_relationship(102, 201);
    manager.add_relationship(103, 202);

    cout << "Total suspects in network: "<< manager.get_suspect_ct() << endl;
    int res[100];
    int bfs_ct = manager.find_connections(101, res, 100);
    cout << "BFS connections: ";
    for (int i = 0; i < bfs_ct; i++)
    {
        cout << res[i] << " ";
    }
    cout << endl;
    int dfs_ct = manager.explore_connections(101, res, 100);
    cout << "DFS connections: ";
    for (int i = 0; i < dfs_ct; i++)
    {
        cout << res[i] << " ";
    }
    cout << endl;
    return 0;
}
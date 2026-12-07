#include <iostream>
#include "graph.h"
using namespace std;

int main()
{
    Graph graph;
    graph.add_vertex(101);
    graph.add_vertex(102);
    graph.add_vertex(103);
    graph.add_vertex(201);
    graph.add_vertex(202);

    graph.add_edge(101, 102);
    graph.add_edge(101, 103);
    graph.add_edge(102, 201);
    graph.add_edge(103, 202);

    int res[100];
    int ct = graph.dfs(101, res, 100);
    cout << "DFS traversal: ";
    for (int i = 0; i < ct; i++)
    {
        cout << res[i] << " ";
    }
    cout << endl<< "Total visited nodes: " << ct << endl;
    return 0;
}

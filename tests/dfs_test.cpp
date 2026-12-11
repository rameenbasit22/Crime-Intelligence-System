#include <iostream>
#include "graph.h"
using namespace std;

int main()
{
    Graph graph;
    graph.add_vertex(SUSPECT_NODE, 101);
    graph.add_vertex(SUSPECT_NODE, 102);
    graph.add_vertex(CASE_NODE, 103);
    graph.add_vertex(EVIDENCE_NODE, 201);
    graph.add_vertex(EVIDENCE_NODE, 202);

    graph.add_edge(SUSPECT_NODE, 101, SUSPECT_NODE, 102);
    graph.add_edge(SUSPECT_NODE, 101, CASE_NODE, 103);
    graph.add_edge(SUSPECT_NODE, 102, EVIDENCE_NODE, 201);
    graph.add_edge(CASE_NODE, 103, EVIDENCE_NODE, 202);

    GraphNode res[100];
    int ct = graph.dfs(SUSPECT_NODE, 101, res, 100);
    cout << "DFS traversal: ";
    for (int i = 0; i < ct; i++)
    {
        cout << res[i].id << " ";
    }
    cout << endl<< "Total visited nodes: " << ct << endl;
    return 0;
}
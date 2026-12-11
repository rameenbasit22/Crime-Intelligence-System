#ifndef GRAPH_H
#define GRAPH_H

enum NodeType
{
    SUSPECT_NODE = 1,
    CASE_NODE = 2,
    EVIDENCE_NODE = 3
};
struct GraphNode
{
    NodeType type;
    int id;
};
class Graph
{
private:
    static const int MAX_VERTICES = 100;
    GraphNode vertices[MAX_VERTICES];
    int adjacency[MAX_VERTICES][MAX_VERTICES];
    int vertex_ct;
    int find_vertex(NodeType type, int id);
    void dfs_helper(
        int current,
        int visited[],
        GraphNode res[],
        int &ct,
        int max_res
    );
public:
    Graph();
    void add_vertex(NodeType type, int id);
    void add_edge(NodeType type1, int id1, NodeType type2, int id2);
    int bfs(NodeType type, int id, GraphNode res[], int max_res);
    int dfs(NodeType type, int id, GraphNode res[], int max_res);
    int get_vertex_ct();
};
#endif
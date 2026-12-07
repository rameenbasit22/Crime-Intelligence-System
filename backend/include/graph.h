#ifndef GRAPH_H
#define GRAPH_H

class Graph
{
private:
    static const int MAX_VERTICES = 100;
    int vertices[MAX_VERTICES];
    int adjacency[MAX_VERTICES][MAX_VERTICES];
    int vertex_ct;
    int find_vertex(int id);

public:
    Graph();
    void add_vertex(int id);
    void add_edge(int id1, int id2);
    int bfs(int start_id, int result[], int max_res);
    int get_vertex_ct();
};
#endif

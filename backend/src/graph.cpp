#include "graph.h"
Graph::Graph()
{
    vertex_ct = 0;
    for (int i = 0; i < MAX_VERTICES; i++)
    {
        vertices[i].type = SUSPECT_NODE;
        vertices[i].id = 0;
        for (int j = 0; j < MAX_VERTICES; j++)
        {
            adjacency[i][j] = 0;
        }
    }
}
int Graph::find_vertex(NodeType type, int id)
{
    for (int i = 0; i < vertex_ct; i++)
    {
        if (vertices[i].type == type && vertices[i].id == id)
        {
            return i;
        }
    }
    return -1;
}
void Graph::add_vertex(NodeType type, int id)
{
    if (id <= 0 || find_vertex(type, id) != -1)
    {
        return;
    }
    if (vertex_ct >= MAX_VERTICES)
    {
        return;
    }
    vertices[vertex_ct].type = type;
    vertices[vertex_ct].id = id;
    vertex_ct++;
}
void Graph::add_edge(NodeType type1, int id1, NodeType type2, int id2)
{
    int idx1 = find_vertex(type1, id1);
    int idx2 = find_vertex(type2, id2);
    if (idx1 == -1 || idx2 == -1 || idx1 == idx2)
    {
        return;
    }
    adjacency[idx1][idx2] = 1;
    adjacency[idx2][idx1] = 1;
}
int Graph::bfs(NodeType type, int id, GraphNode res[], int max_res)
{
    int start = find_vertex(type, id);
    if (start == -1 || max_res <= 0)
    {
        return 0;
    }
    int visited[MAX_VERTICES] = {0};
    int queue[MAX_VERTICES];
    int front = 0;
    int rear = 0;
    int ct = 0;
    visited[start] = 1;
    queue[rear++] = start;
    while (front < rear && ct < max_res)
    {
        int curr = queue[front++];
        res[ct] = vertices[curr];
        ct++;
        for (int i = 0; i < vertex_ct; i++)
        {
            if (adjacency[curr][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
    return ct;
}
void Graph::dfs_helper(
    int current,
    int visited[],
    GraphNode res[],
    int &ct,
    int max_res
)
{
    if (ct >= max_res)
    {
        return;
    }
    visited[current] = 1;
    res[ct] = vertices[current];
    ct++;
    for (int i = 0; i < vertex_ct; i++)
    {
        if (adjacency[current][i] == 1 && visited[i] == 0)
        {
            dfs_helper(i, visited, res, ct, max_res);
        }
        if (ct >= max_res)
        {
            return;
        }
    }
}
int Graph::dfs(NodeType type, int id, GraphNode res[], int max_res)
{
    int start = find_vertex(type, id);
    if (start == -1 || max_res <= 0)
    {
        return 0;
    }
    int visited[MAX_VERTICES] = {0};
    int ct = 0;
    dfs_helper(start, visited, res, ct, max_res);
    return ct;
}
int Graph::get_vertex_ct()
{
    return vertex_ct;
}
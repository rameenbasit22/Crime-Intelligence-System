#include "graph.h"

Graph::Graph()
{
    vertex_ct = 0;
    for (int i = 0; i < MAX_VERTICES; i++)
    {
        vertices[i] = 0;
        for (int j = 0; j < MAX_VERTICES; j++)
        {
            adjacency[i][j] = 0;
        }
    }
}
int Graph::find_vertex(int id)
{
    for (int i = 0; i < vertex_ct; i++)
    {
        if (vertices[i] == id)
        {
            return i;
        }
    }
    return -1;
}
void Graph::add_vertex(int id)
{
    if (find_vertex(id) != -1)
    {
        return;
    }
    if (vertex_ct >= MAX_VERTICES)
    {
        return;
    }
    vertices[vertex_ct] = id;
    vertex_ct++;
}
void Graph::add_edge(int id1, int id2)
{
    int idx1 = find_vertex(id1);
    int idx2 = find_vertex(id2);
    if (idx1 == -1 || idx2 == -1)
    {
        return;
    }
    adjacency[idx1][idx2] = 1;
    adjacency[idx2][idx1] = 1;
}
int Graph::bfs(int start_id, int res[], int max_res)
{
    int start = find_vertex(start_id);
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
    queue[rear] = start;
    rear++;
    while (front < rear && ct < max_res)
    {
        int curr = queue[front];
        front++;
        res[ct] = vertices[curr];
        ct++;
        for (int i = 0; i < vertex_ct; i++)
        {
            if (adjacency[curr][i] == 1 && visited[i] == 0)
            {
                visited[i] = 1;
                queue[rear] = i;
                rear++;
            }
        }
    }
    return ct;
}
void Graph::dfs_helper(
    int current,
    int visited[],
    int result[],
    int &ct,
    int max_result
)
{
    if (ct >= max_result)
    {
        return;
    }
    visited[current] = 1;
    result[ct] = vertices[current];
    ct++;

    for (int i = 0; i < vertex_ct; i++)
    {
        if (adjacency[current][i] == 1 && visited[i] == 0)
        {
            dfs_helper(i, visited, result, ct, max_result);
        }
        if (ct >= max_result)
        {
            return;
        }
    }
}
int Graph::dfs(int start_id, int res[], int max_res)
{
    int start = find_vertex(start_id);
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

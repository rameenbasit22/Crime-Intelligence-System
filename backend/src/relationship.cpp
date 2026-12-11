#include "relationship.h"

RelationshipManager::RelationshipManager()
{
    edge_ct = 0;
}
void RelationshipManager::add_suspect(int suspect_id)
{
    if (suspect_id > 0)
    {
        graph.add_vertex(suspect_id);
    }
}
void RelationshipManager::load_suspect(int suspect_id)
{
    add_suspect(suspect_id);
}
void RelationshipManager::add_relationship(int suspect_id1, int suspect_id2)
{
    if (suspect_id1 <= 0 || suspect_id2 <= 0 || suspect_id1 == suspect_id2 || edge_ct >= 200)
    {
        return;
    }
    for (int i = 0; i < edge_ct; i++)
    {
        if ((edges[i][0] == suspect_id1 && edges[i][1] == suspect_id2) || (edges[i][0] == suspect_id2 && edges[i][1] == suspect_id1))
        {
            return;
        }
    }
    graph.add_vertex(suspect_id1);
    graph.add_vertex(suspect_id2);
    graph.add_edge(suspect_id1, suspect_id2);

    edges[edge_ct][0] = suspect_id1;
    edges[edge_ct][1] = suspect_id2;
    edge_ct++;
}
int RelationshipManager::find_connections(int suspect_id, int res[], int max_res)
{
    return graph.bfs(suspect_id, res, max_res);
}
int RelationshipManager::explore_connections(int suspect_id, int res[], int max_res)
{
    return graph.dfs(suspect_id, res, max_res);
}
int RelationshipManager::get_suspect_ct()
{
    return graph.get_vertex_ct();
}
int RelationshipManager::get_edge_ct()
{
    return edge_ct;
}
int RelationshipManager::get_edge_suspect1(int idx)
{
    if (idx < 0 || idx >= edge_ct)
       {
         return 0;
       } 

    return edges[idx][0];
}
int RelationshipManager::get_edge_suspect2(int idx)
{
    if (idx < 0 || idx >= edge_ct)
       {
         return 0;
       }
    return edges[idx][1];
}
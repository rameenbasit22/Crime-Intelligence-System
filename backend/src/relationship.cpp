#include "relationship.h"
void RelationshipManager::add_suspect(int suspect_id)
{
    if (suspect_id > 0)
    {
        graph.add_vertex(suspect_id);
    }
}
void RelationshipManager::add_relationship(int suspect_id1, int suspect_id2)
{
    if (suspect_id1 > 0 && suspect_id2 > 0 && suspect_id1 != suspect_id2)
    {
        graph.add_edge(suspect_id1, suspect_id2);
    }
}
int RelationshipManager::find_connections(int suspect_id,int res[],int max_res)
{
    return graph.bfs(suspect_id, res, max_res);
}
int RelationshipManager::explore_connections(int suspect_id,int res[],int max_res)
{
    return graph.dfs(suspect_id, res, max_res);
}
int RelationshipManager::get_suspect_ct()
{
    return graph.get_vertex_ct();
}
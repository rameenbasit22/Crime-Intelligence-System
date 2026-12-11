#include "relationship.h"

RelationshipManager::RelationshipManager()
{
    edge_ct = 0;
}
void RelationshipManager::add_suspect(int suspect_id)
{
    if (suspect_id > 0)
    {
        graph.add_vertex(SUSPECT_NODE, suspect_id);
    }
}
void RelationshipManager::add_case(int case_id)
{
    if (case_id > 0)
    {
        graph.add_vertex(CASE_NODE, case_id);
    }
}
void RelationshipManager::add_evidence(int evidence_id)
{
    if (evidence_id > 0)
    {
        graph.add_vertex(EVIDENCE_NODE, evidence_id);
    }
}
void RelationshipManager::load_suspect(int suspect_id)
{
    add_suspect(suspect_id);
}
void RelationshipManager::add_relationship(
    NodeType type1,
    int id1,
    NodeType type2,
    int id2
)
{
    if (id1 <= 0 || id2 <= 0 || edge_ct >= 200)
    {
        return;
    }
    if (type1 < SUSPECT_NODE || type1 > EVIDENCE_NODE || type2 < SUSPECT_NODE || type2 > EVIDENCE_NODE)
    {
        return;
    }
    if (type1 == type2 && id1 == id2)
    {
        return;
    }
    for (int i = 0; i < edge_ct; i++)
    {
        bool same_order =
            edges[i].type1 == type1 &&
            edges[i].id1 == id1 &&
            edges[i].type2 == type2 &&
            edges[i].id2 == id2;
        bool reverse_order =
            edges[i].type1 == type2 &&
            edges[i].id1 == id2 &&
            edges[i].type2 == type1 &&
            edges[i].id2 == id1;
        if (same_order || reverse_order)
        {
            return;
        }
    }
    graph.add_vertex(type1, id1);
    graph.add_vertex(type2, id2);
    graph.add_edge(type1, id1, type2, id2);
    edges[edge_ct].type1 = type1;
    edges[edge_ct].id1 = id1;
    edges[edge_ct].type2 = type2;
    edges[edge_ct].id2 = id2;
    edge_ct++;
}
int RelationshipManager::find_connections(
    NodeType type,
    int id,
    GraphNode res[],
    int max_res
)
{
    return graph.bfs(type, id, res, max_res);
}
int RelationshipManager::explore_connections(
    NodeType type,
    int id,
    GraphNode res[],
    int max_res
)
{
    return graph.dfs(type, id, res, max_res);
}
int RelationshipManager::get_node_ct()
{
    return graph.get_vertex_ct();
}
int RelationshipManager::get_edge_ct()
{
    return edge_ct;
}
NodeType RelationshipManager::get_edge_type1(int idx)
{
    if (idx < 0 || idx >= edge_ct)
    {
        return SUSPECT_NODE;
    }
    return edges[idx].type1;
}
int RelationshipManager::get_edge_id1(int idx)
{
    if (idx < 0 || idx >= edge_ct)
    {
        return 0;
    }
    return edges[idx].id1;
}
NodeType RelationshipManager::get_edge_type2(int idx)
{
    if (idx < 0 || idx >= edge_ct)
    {
        return SUSPECT_NODE;
    }
    return edges[idx].type2;
}
int RelationshipManager::get_edge_id2(int idx)
{
    if (idx < 0 || idx >= edge_ct)
    {
        return 0;
    }
    return edges[idx].id2;
}
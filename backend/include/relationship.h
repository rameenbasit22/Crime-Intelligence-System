#ifndef RELATIONSHIP_H
#define RELATIONSHIP_H
#include "graph.h"

class RelationshipManager
{
private:
    Graph graph;
    struct Edge
    {
        NodeType type1;
        int id1;
        NodeType type2;
        int id2;
    };
    Edge edges[200];
    int edge_ct;

public:
    RelationshipManager();
    void add_suspect(int suspect_id);
    void add_case(int case_id);
    void add_evidence(int evidence_id);
    void add_relationship(
        NodeType type1,
        int id1,
        NodeType type2,
        int id2
    );
    int find_connections(
        NodeType type,
        int id,
        GraphNode res[],
        int max_res
    );
    int explore_connections(
        NodeType type,
        int id,
        GraphNode res[],
        int max_res
    );
    int get_node_ct();
    int get_edge_ct();
    NodeType get_edge_type1(int idx);
    int get_edge_id1(int idx);
    NodeType get_edge_type2(int idx);
    int get_edge_id2(int idx);
    void load_suspect(int suspect_id);
};
#endif
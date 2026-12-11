#ifndef RELATIONSHIP_H
#define RELATIONSHIP_H
#include "graph.h"

class RelationshipManager
{
private:
    Graph graph;
    int edges[200][2];
    int edge_ct;
public:
    RelationshipManager();
    void add_suspect(int suspect_id);
    void add_relationship(int suspect_id1, int suspect_id2);
    int find_connections(int suspect_id, int res[], int max_res);
    int explore_connections(int suspect_id, int res[], int max_res);
    int get_suspect_ct();
    int get_edge_ct();
    int get_edge_suspect1(int idx);
    int get_edge_suspect2(int idx);
    void load_suspect(int suspect_id);
};
#endif
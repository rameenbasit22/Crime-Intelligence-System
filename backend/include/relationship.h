#ifndef RELATIONSHIP_H
#define RELATIONSHIP_H
#include "graph.h"

class RelationshipManager
{
private:
    Graph graph;
public:
    void add_suspect(int suspect_id);
    void add_relationship(int suspect_id1, int suspect_id2);
    int find_connections(int suspect_id, int res[], int max_res);
    int explore_connections(int suspect_id, int res[], int max_res);
    int get_suspect_ct();
};
#endif
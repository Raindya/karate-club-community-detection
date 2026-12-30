#ifndef COMMUNITY_H
#define COMMUNITY_H

#include "graph.h"

// optional_communities NULL ise graph icindeki community_id degerleri kullanilir.
double CalculateModularity(struct Graph* graph, int* optional_communities);
void printGroupedCommunities(int* communities, int V);

#endif

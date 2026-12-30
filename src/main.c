#include <stdio.h>
#include "graph.h"
#include "community.h"
#include "fast_greedy.h"
#include "louvain.h"
#include "friendship.h"
#include "popularity.h"

int main(){
    
    int V = 34;
    struct Graph* graph = createGraph(V);
    if (!read_text(graph)) {
        freeGraph(graph);
        return 1;
    }
    printfGraph(graph );
    printf("\n\n=== FAST GREEDY ALGORITMASI BASLIYOR ===\n");
    FastGreedyCommunityDetection(graph);
    printf("\n\n=== LOUVAIN ALGORITMASI BASLIYOR ===\n");
    printf("Modularity (Q): %f\n",CalculateModularity(graph,NULL)) ;
    ExecuteLouvainAlgorithm(graph) ;
    FriendshipAlgorithm(graph);
    PopularityAlgorithm(graph);

    freeGraph(graph);
    return 0;
}

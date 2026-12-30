#include <stdio.h>
#include "community.h"

//printfler düzgün gözüksün diye yazılmış bir fonksiyondur.
void printGroupedCommunities(int* communities, int V) {
    printf("\n-------------------------------------------------------------");
    printf("\n   TOPLULUK (COMMUNITY) YAPISI ");
    printf("\n-------------------------------------------------------------\n");

    for (int i = 0; i < V; i++) {
        int current_comm_id = communities[i];
        
        int already_printed = 0;
        for (int j = 0; j < i; j++) {
            if (communities[j] == current_comm_id) {
                already_printed = 1;
                break;
            }
        }
        
        if (!already_printed) {
            printf("Community %-2d : [ ", current_comm_id);
            int count = 0;
            for (int k = 0; k < V; k++) {
                if (communities[k] == current_comm_id) {
                    printf("%d ", k + 1); 
                    count++;
                }
            }
            printf("] -> (%d Uye)\n", count);
        }
    }
    printf("-------------------------------------------------------------\n");

}

double CalculateModularity(struct Graph* graph, int *optional_communities) {
    double Q = 0.0;
    int V = graph->vertices;
    
    double two_m = 0.0;
    for(int i = 0; i < V; i++) {
        two_m += (double)getDegree(graph, i);
    }

    for(int i = 0; i < V; i++){
        for(int j = 0; j < V; j++){
            // Fast Greedy ve Louvain Algoritmalarını yazarken communities kısmını
            // birinde arguman olarak digerini ise fonksiyonun icinde tanımladıgım icin boyle bir sey yaptim.
            int comm_i = (optional_communities != NULL) ? optional_communities[i] : graph->array[i].community_id;
            int comm_j = (optional_communities != NULL) ? optional_communities[j] : graph->array[j].community_id;

            if(comm_i == comm_j){
                int A_ij = areConnected(graph, i, j);
                
                double k_i = (double)getDegree(graph, i);
                double k_j = (double)getDegree(graph, j);

                Q += (A_ij - ((k_i * k_j) / two_m));
            }
        }
    }
    return Q / two_m;
}

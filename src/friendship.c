#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "community.h"
#include "friendship.h"

void FriendshipAlgorithm(struct Graph* graph) {
    int V = graph->vertices;
    
    int* communities = (int*)malloc(V * sizeof(int));
    int* best_communities = (int*)malloc(V * sizeof(int));
    
    for(int i=0; i<V; i++) {
        communities[i] = i;
        best_communities[i] = i;
    }

    printf("\n******************************");
    printf("\n*** FRIENDSHIP ALGORITMASI ***");
    printf("\n******************************\n");
    
    double best_Q = CalculateModularity(graph, communities);
    printf("Baslangic Modularity: %f\n", best_Q);

    for(int step = 0; step < V - 1; step++) {
        double max_value = -1.0;
        int nodeU = -1;
        int nodeV = -1;
        
        // Tüm kenarları tara: Farklı grupta olup birbirine en çok benzeyenleri bul
        for(int i=0; i<V; i++) {
            struct Node* temp = graph->array[i].head;
            while(temp) {
                int j = temp->dest;
                
                if (i < j && communities[i] != communities[j]) {
                    
                    double intersection = (double)getCommonNeighbors(graph, i, j);
                    double degreeU = (double)getNeighborCount(graph, i);
                    double degreeV = (double)getNeighborCount(graph, j);

                    double numerator = intersection + 1.0; 
                    double min_degree = (degreeU < degreeV) ? degreeU : degreeV;
                    
                    double score = 0.0;
                    if(min_degree > 0) {
                        score = numerator / min_degree; 
                    }
                    
                    // Eşitlik durumunda Tie-Breaker (Büyük gruba katılmayı teşvik et)
                    if (score > max_value) {
                        max_value = score;
                        nodeU = i;
                        nodeV = j;
                    } 
                    else if (score == max_value) {
                         // Skorlar eşitse, toplam derecesi daha büyük olan çifti seç (Merkeze çekim)
                         double current_total_deg = degreeU + degreeV;
                         double best_total_deg = 0;
                         if(nodeU != -1) {
                             best_total_deg = (double)(getNeighborCount(graph, nodeU) + getNeighborCount(graph, nodeV));
                         }
                         
                         if(current_total_deg > best_total_deg) {
                             nodeU = i;
                             nodeV = j;
                         }
                    }
                }
                temp = temp->next;
            }
        }
        
        // Eğer birleştirecek uygun çift kalmadıysa çık
        if (nodeU == -1) break;
        
        // Birleştirme İşlemi
        int old_id = communities[nodeV]; 
        int new_id = communities[nodeU]; 
        
        for(int i=0; i<V; i++) {
            if(communities[i] == old_id) {
                communities[i] = new_id;
            }
        }
        
        // Modularity kontrolü
        double current_Q = CalculateModularity(graph, communities);
        
        // Modularity artıyorsa veya çok az azalıyorsa (yerel maksimumdan kaçmak için) kabul et.
        if (current_Q > best_Q) {
            best_Q = current_Q;
            memcpy(best_communities, communities, V * sizeof(int));
        }
    }
    
    printf("\n--- ALGORITMA TAMAMLANDI ---\n");
    printf("En Yuksek Modularity (Q): %f\n", best_Q);
    
    printGroupedCommunities(best_communities, V);
    
    free(communities);
    free(best_communities);
}

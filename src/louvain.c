#include <stdio.h>
#include <stdlib.h>
#include "community.h"
#include "louvain.h"

static double getSigmaTot(struct Graph* graph, int target_community) {
    double sigma_tot = 0.0 ;
    for (int i = 0; i < graph->vertices; i++) {
        if (graph->array[i].community_id == target_community) {
            sigma_tot += (double)getDegree(graph, i) ;
        }
    }
    return sigma_tot ;
}

static float CalculateDeltaQ(struct Graph* graph, int node, int target_community){
    double two_m = graph -> edges *2 ;

    double k_i = (double)getDegree(graph, node) ;
    double k_i_in = 0.0 ;
    int current_community = graph->array[node].community_id ;

    graph->array[node].community_id = -1 ;
    struct Node* temp = graph->array[node].head ;
    while(temp != NULL){
        int neighbor = temp->dest ;
        if (graph->array[neighbor].community_id == target_community) {
            k_i_in += (double)temp->weight ;
        }
        temp = temp->next ;
    }
    double sigma_tot = getSigmaTot(graph,target_community);
    double orig_tot = getSigmaTot(graph,current_community);

    double k_i_original = 0.0;
    struct Node* temp2 = graph->array[node].head;
    while(temp2){
        int neighbor = temp2->dest;
        if (graph->array[neighbor].community_id == current_community){
            k_i_original += temp2->weight;
        }
        temp2 = temp2->next;
    }

    // Formül 

    graph->array[node].community_id = current_community ;
    double term1 = k_i_in / two_m;
    double term2 = (sigma_tot * k_i) / (two_m * two_m);
    double term3 = (k_i_original) / (two_m);
    double term4 = (orig_tot * k_i) / (two_m * two_m);

    return (float)(term1 - term2 - term3 + term4);
}

static void LouvainPhase1CommunityDetection(struct Graph* graph){
    for(int i=0; i< graph->vertices ; i++){
            graph->array[i].community_id = i ;
    }
        
    printf("\n--- Louvain Phase 1 Basladi ---\n") ;
    int improvement = 1 ;
    
    while(improvement){
        improvement = 0 ;
        for(int i = 0 ; i < graph -> vertices ; i++){
            struct Node* temp = graph -> array[i].head ;
            int best_community = graph->array[i].community_id ;
            double best_increase = 0.0 ;

            // Mevcut topluluğu çıkar
            int current_community = graph->array[i].community_id ;
            // Komşu toplulukları kontrol et
            while(temp != NULL){
                int neighbor = temp -> dest ;
                int neighbor_community = graph->array[neighbor].community_id ;
                if(neighbor_community != current_community){
                    double delta_Q = 0.0 ;
                    delta_Q = CalculateDeltaQ(graph , i , neighbor_community) ;

                    if(delta_Q > best_increase){
                        best_increase = delta_Q ;
                        best_community = neighbor_community ;
                    }
                }
                temp = temp -> next ;
            }

            // En iyi topluluğa geçiş yap
            if(best_community != current_community){
                graph -> array[i].community_id = best_community ;
                improvement = 1 ;
            }
        }
    }

    for(int i = 0 ; i < graph->vertices ; i++){
        printf("Node %d -> Community %d\n", i + 1, graph->array[i].community_id) ;
    }
    printf("\n--- Louvain Phase 1 Tamamlandi ---\n");
}

static int CalculateWeightBetweenCommunities(struct Graph* graph, int community1, int community2){
    int total = 0;
    for (int i = 0; i < graph->vertices; i++){
        if (graph->array[i].community_id != community1){
            continue;
        }
        for (int j = 0; j < graph->vertices; j++){
            if (graph->array[j].community_id != community2){
                continue;
            }
            struct Node* current = graph->array[i].head;
            while (current != NULL) {
            if (current->dest == j){
                total += current->weight ;
            }
            current = current->next ;
            }
        }
    }  
    return total;
}

// membership[v]: orijinal v dugumunun su an hangi super dugumun icinde oldugu.
// Graf her kuculdugunde bu dizi yeni super dugum numaralarina gore guncellenir.
static struct Graph* LouvainPhase2CommunityDetection(struct Graph* graph, int* membership, int original_V){
    int V = graph -> vertices ;

    int comm_arr[V] ;
    int arr_count = 0 ;
    comm_arr[arr_count] = graph->array[arr_count].community_id ;
    arr_count++;
    int seen = 0;
    for (int i = 1; i < graph->vertices; i++){
        seen = 0;
        for (int j = 0; j < arr_count; j++){
            if (graph->array[i].community_id == comm_arr[j]){
                seen = 1;
            }
        }
        if (seen == 0){
            comm_arr[arr_count] = graph->array[i].community_id;
            arr_count++;
        }
    }

    for (int v = 0; v < original_V; v++){
        int community = graph->array[membership[v]].community_id;
        for (int j = 0; j < arr_count; j++){
            if (comm_arr[j] == community){
                membership[v] = j;
                break;
            }
        }
    }

    struct Graph* new_graph = createGraph(arr_count) ;

    for (int i = 0; i < arr_count; i++){
        for (int j = i; j < arr_count; j++){
            if (i==j){
                addEdge(new_graph,i,j,(CalculateWeightBetweenCommunities(graph,comm_arr[i],comm_arr[j])/2));
                continue;
            }
            addEdge(new_graph,i,j,CalculateWeightBetweenCommunities(graph,comm_arr[i],comm_arr[j]));
        }               
    }
    printf("Toplam Edges Sayisi : %d",new_graph -> edges) ;

    printf("\n--- Louvain Phase 2 Tamamlandi ---\n") ;
    printf("Yeni Modularity (Q): %f\n",CalculateModularity(graph,NULL)) ;
    return new_graph;
}

void ExecuteLouvainAlgorithm(struct Graph* graph){
    struct Graph* currentGraph = graph;
    int pass = 0;
    int V = graph->vertices;

    // Baslangicta her orijinal dugum kendi super dugumudur.
    int* membership = (int*)malloc(V * sizeof(int));
    for(int i = 0; i < V; i++) membership[i] = i;
    
    while(1){
        pass++;
        printf("\n=========================================");
        printf("\n>>> PASS %d (Mevcut Dugum Sayisi: %d) <<<", pass, currentGraph->vertices);
        printf("\n=========================================\n");

        LouvainPhase1CommunityDetection(currentGraph);

        int* comms = (int*)malloc(currentGraph->vertices * sizeof(int));
        for(int i=0; i<currentGraph->vertices; i++) comms[i] = currentGraph->array[i].community_id;
        printGroupedCommunities(comms, currentGraph->vertices);
        free(comms);
        
        double currentQ = CalculateModularity(currentGraph, NULL);
        printf("Pass %d Sonunda Modularity (Q): %f\n", pass, currentQ);
        struct Graph* nextGraph = LouvainPhase2CommunityDetection(currentGraph, membership, V);
        if (nextGraph->vertices == currentGraph->vertices) {
            printf("\n------------------------------------------------");
            printf("\n SONUC: Graf daha fazla kuculemiyor. Optimuma ulasildi.");
            printf("\n------------------------------------------------\n");
            freeGraph(nextGraph);
            break;
        }

        // Ara graflar bize ait; orijinal grafi main serbest birakir.
        if (currentGraph != graph) freeGraph(currentGraph);
        currentGraph = nextGraph;
    }
    if (currentGraph != graph) freeGraph(currentGraph);

    printf("\n*** LOUVAIN ALGORITMASI TAMAMLANDI ***\n");
    printf("Final Modularity: %f\n", CalculateModularity(graph, membership));
    printGroupedCommunities(membership, V);
    free(membership);
}

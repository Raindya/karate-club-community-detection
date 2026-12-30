#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "community.h"
#include "popularity.h"

typedef struct EdgeInfo {
    int src;
    int dest;
    int priority; // 1000 * (ortak komsu + 1) / (derece toplami + 1)
} EdgeInfo;

// qsort için karşılaştırma fonksiyonu (Büyükten küçüğe sıralar)
static int compareEdges(const void* a, const void* b) {
    EdgeInfo* edge1 = (EdgeInfo*)a;
    EdgeInfo* edge2 = (EdgeInfo*)b;
    return edge2->priority - edge1->priority; 
}

void PopularityAlgorithm(struct Graph* graph) {
    int V = graph->vertices;
    
    int* communities = (int*)malloc(V * sizeof(int));
    int* best_communities = (int*)malloc(V * sizeof(int));
    
    for(int i = 0; i < V; i++) {
        communities[i] = i;
        best_communities[i] = i;
    }

    EdgeInfo* edgeList = (EdgeInfo*)malloc(V * V * sizeof(EdgeInfo));
    int edgeCount = 0;

    for (int i = 0; i < V; i++) {
        struct Node* temp = graph->array[i].head;
        while(temp) {
            int j = temp->dest;
            if (i < j) { // Her kenarı sadece bir kez al (1-2 aldıysak 2-1 alma)
                edgeList[edgeCount].src = i;
                edgeList[edgeCount].dest = j;
                // ÖNCELİK PUANI: Ortak komşu sayısı, derece toplamına oranlanır.
                // Ortak çevresi güçlü kenarlar öne çıkar, çok bağlantılı düğümler dengelenir.
                int common = getCommonNeighbors(graph, i, j);
                long numerator = (common + 1) * 1000;
                long denominator = getDegree(graph, i) + getDegree(graph, j) + 1;
                edgeList[edgeCount].priority = (int)(numerator / denominator);
                edgeCount++;
            }
            temp = temp->next;
        }
    }

    // 3. Kenarları öncelik puanına göre SIRALA
    qsort(edgeList, edgeCount, sizeof(EdgeInfo), compareEdges);

    printf("\n******************************");
    printf("\n*** POPULERLIK ALGORITMASI ***");
    printf("\n******************************\n");
    
    // Başlangıç Modularity
    double best_Q = CalculateModularity(graph, communities);
    printf("Baslangic Modularity: %f\n", best_Q);

    int merge_count = 0;

    // 4. Sıralı kenarlar üzerinden ilerle ve birleştir
    for(int k = 0; k < edgeCount; k++) {
        int u = edgeList[k].src;
        int v = edgeList[k].dest;

        // Eğer zaten aynı gruptalarsa işlem yapma
        if(communities[u] == communities[v]) continue;

        // Birleştirme Denemesi Yap
        int old_id = communities[v];
        int new_id = communities[u];
        
        // Geçici bir dizi üzerinde dene
        int* temp_communities = (int*)malloc(V * sizeof(int));
        memcpy(temp_communities, communities, V * sizeof(int));
        
        for(int i = 0; i < V; i++) {
            if(temp_communities[i] == old_id) {
                temp_communities[i] = new_id;
            }
        }

        double current_Q = CalculateModularity(graph, temp_communities);

        // Eğer Modularity artıyorsa (veya eşitse) birleşmeyi onayla
        if(current_Q > best_Q) {
            best_Q = current_Q;
            
            // Gerçek diziyi güncelle
            for(int i = 0; i < V; i++) {
                if(communities[i] == old_id) {
                    communities[i] = new_id;
                }
            }
            memcpy(best_communities, communities, V * sizeof(int));
            merge_count++;
            
            printf("Birlesti: %d ve %d (Oncelik Puani: %d) -> Yeni Q: %.4f\n", u+1, v+1, edgeList[k].priority, best_Q);
        }
        
        free(temp_communities);
    }

    int unique_communities = 0;
    
    for(int i = 0; i < V; i++) {
        int c_id = communities[i];
        int seen = 0;
        for(int j=0; j<i; j++){
            if(communities[j] == c_id) {
                seen = 1;
                break;
            }
        }
        if(!seen) unique_communities++;
    }


    printf("\n--- ALGORITMA TAMAMLANDI ---\n");
    printf("Toplam Adim (Birlestirme): %d\n", merge_count);
    printf("Olusan Community Sayisi: %d\n", unique_communities);
    printf("En Yuksek Modularity (Q): %f\n", best_Q);
    
    printGroupedCommunities(best_communities, V);

    free(communities);
    free(best_communities);
    free(edgeList);
}

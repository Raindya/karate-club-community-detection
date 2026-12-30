#include <stdio.h>
#include <stdlib.h>
#include "graph.h"

struct Node* CreateNode(int dest, int weight){
    struct Node* newNode = malloc(sizeof(struct Node)) ;
    newNode->dest = dest ;
    newNode->weight = weight ;
    newNode->next = NULL ;
    return newNode ;
}

struct Graph* createGraph(int vertices){
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph)) ;
    graph->vertices = vertices ;
    graph->edges = 0 ;
    graph->array = (AdjList*)malloc(vertices * sizeof(AdjList)) ;

    for(int i = 0 ; i < vertices ; i++){
        graph->array[i].head = NULL ;
        graph->array[i].community_id = i ;
    }
    return graph ;
}

void addEdge(struct Graph* graph, int src, int dest, int weight){
    struct Node* newNode1 = CreateNode(dest, weight) ;
    newNode1->next = graph->array[src].head ;
    graph->array[src].head = newNode1 ;

    struct Node* newNode2 = CreateNode(src, weight) ;
    newNode2->next = graph->array[dest].head ;
    graph->array[dest].head = newNode2 ;

    graph->edges += weight ;
}

int read_text(Graph* graph){
    FILE* file = fopen("data/graph_data.txt","r");
    if (file == NULL) {
        perror("data/graph_data.txt acilamadi");
        return 0;
    }

    int u, v;
    while (fscanf(file, "%d %d", &u, &v) == 2) {
        addEdge(graph, u-1, v-1, 1); // Dosyada 1-34, dizide 0-33
    }
    fclose(file);
    return 1;
}

// Once her dugumun komsu listesini, sonra diziyi, en son grafi serbest birakir.
void freeGraph(struct Graph* graph){
    if (graph == NULL) return;

    for (int i = 0; i < graph->vertices; i++) {
        struct Node* temp = graph->array[i].head;
        while (temp) {
            struct Node* next = temp->next; // free'den once sonrakini sakla
            free(temp);
            temp = next;
        }
    }
    free(graph->array);
    free(graph);
}

void printfGraph(struct Graph* graph){
    printf("--- Zachary Karate Club Graph (Adjacency List) ---\n") ;
    printf("--- Graph Yapisi Baslangici (Toplam Dugum: %d, Toplam Kenar: %d) ---\n", graph->vertices, graph->edges) ;

    for(int i = 0 ; i < graph -> vertices ; i++){
        struct Node* temp = graph -> array[i].head ;
        printf("\n Node %d komsulari:\n head ", i + 1) ;
        while(temp){
            printf("-> %d " , temp -> dest + 1) ;
            temp = temp -> next ;
        }
        printf("\n") ;
    }
    printf("--- Graph Yapisi Sonu ---\n") ;
}

int getDegree(struct Graph* graph, int i){
    int degree = 0 ;
    struct Node* temp = graph -> array[i].head ;
    while(temp){
        degree += temp -> weight ;
        temp = temp -> next ;
    }
    return degree ;
}

int areConnected(struct Graph* graph,int i, int v){
    struct Node* temp = graph -> array[i].head ;
    int total = 0 ;
    while(temp){
        if (temp -> dest == v) {
            total += temp -> weight ; 
        }
        temp = temp -> next ;
    }
    return total ; 
}

int getNeighborCount(struct Graph* graph, int u) {
    int count = 0;
    struct Node* temp = graph->array[u].head;
    while(temp) {
        count++;
        temp = temp->next;
    }
    return count;
}

int getCommonNeighbors(struct Graph* graph, int u, int v) {
    int count = 0;
    struct Node* tempU = graph->array[u].head;
    
    // u'nun her komşusu için, v'nin listesinde var mı diye bak
    while(tempU) {
        int neighborU = tempU->dest;
        
        struct Node* tempV = graph->array[v].head;
        while(tempV) {
            if (tempV->dest == neighborU) {
                count++;
                break; // Bulundu, sonraki komşuya geç
            }
            tempV = tempV->next;
        }
        tempU = tempU->next;
    }
    return count;
}

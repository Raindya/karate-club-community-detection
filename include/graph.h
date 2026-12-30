#ifndef GRAPH_H
#define GRAPH_H

typedef struct Node{
    int dest ;
    int weight ;
    struct Node* next ;
}Node;

typedef struct AdjList{
    int community_id ;
    struct Node* head ;
}AdjList;

typedef struct Graph{
    int vertices ;
    int edges ;
    AdjList* array ;
}Graph;

struct Node* CreateNode(int dest, int weight);
struct Graph* createGraph(int vertices);
void addEdge(struct Graph* graph, int src, int dest, int weight);
int read_text(Graph* graph); // Basarili ise 1, dosya acilamazsa 0 doner
void freeGraph(struct Graph* graph);
void printfGraph(struct Graph* graph);

int getDegree(struct Graph* graph, int i);
int areConnected(struct Graph* graph, int i, int v);
int getNeighborCount(struct Graph* graph, int u);
int getCommonNeighbors(struct Graph* graph, int u, int v);

#endif


#include <stdio.h>
#include <stdlib.h>

typedef struct Edge {
    int src, dest, weight;
} Edge;

typedef struct Graph {
    int V, E;
    Edge* edges;
} Graph;

Graph* createGraph(int V, int E) {
    Graph* graph = malloc(sizeof(Graph));
    graph->V = V;
    graph->E = E;
    graph->edges = malloc(E * sizeof(Edge));
    return graph;
}

int find(int parent[], int i) {
    if (parent[i] != i) parent[i] = find(parent, parent[i]);
    return parent[i];
}

void unionSet(int parent[], int rankArr[], int x, int y) {
    int xroot = find(parent, x);
    int yroot = find(parent, y);
    if (rankArr[xroot] < rankArr[yroot]) parent[xroot] = yroot;
    else if (rankArr[xroot] > rankArr[yroot]) parent[yroot] = xroot;
    else { parent[yroot] = xroot; rankArr[xroot]++; }
}

int cmpEdge(const void* a, const void* b) {
    return ((Edge*)a)->weight - ((Edge*)b)->weight;
}

void kruskalMST(Graph* graph) {
    int V = graph->V;
    Edge result[V];
    qsort(graph->edges, graph->E, sizeof(Edge), cmpEdge);
    int e = 0;
    int i = 0;
    int *parent = malloc(V * sizeof(int));
    int *rankArr = malloc(V * sizeof(int));
    for (int v = 0; v < V; v++) { parent[v] = v; rankArr[v] = 0; }
    printf("Edges sorted by weight:\n");
    for (int k = 0; k < graph->E; k++)
        printf("%d - %d : %d\n", graph->edges[k].src, graph->edges[k].dest, graph->edges[k].weight);
    while (e < V - 1 && i < graph->E) {
        Edge next_edge = graph->edges[i++];
        int x = find(parent, next_edge.src);
        int y = find(parent, next_edge.dest);
        if (x != y) {
            result[e++] = next_edge;
            unionSet(parent, rankArr, x, y);
            printf("Added edge %d-%d with weight %d to MST\n", next_edge.src, next_edge.dest, next_edge.weight);
        } else {
            printf("Skipping edge %d-%d (would form cycle)\n", next_edge.src, next_edge.dest);
        }
    }
    printf("\nResulting MST edges:\n");
    for (i = 0; i < e; i++) printf("%d - %d : %d\n", result[i].src, result[i].dest, result[i].weight);
    free(parent); free(rankArr);
}

int main() {
    int V = 4;
    int E = 5;
    Graph* graph = createGraph(V, E);
    graph->edges[0].src = 0; graph->edges[0].dest = 1; graph->edges[0].weight = 10;
    graph->edges[1].src = 0; graph->edges[1].dest = 2; graph->edges[1].weight = 6;
    graph->edges[2].src = 0; graph->edges[2].dest = 3; graph->edges[2].weight = 5;
    graph->edges[3].src = 1; graph->edges[3].dest = 3; graph->edges[3].weight = 15;
    graph->edges[4].src = 2; graph->edges[4].dest = 3; graph->edges[4].weight = 4;
    kruskalMST(graph);
    free(graph->edges); free(graph);
    return 0;
}

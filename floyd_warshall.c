
#include <stdio.h>
#define INF 99999
void printMatrix(int dist[][4], int V) {
    for (int i=0;i<V;i++) {
        for (int j=0;j<V;j++) {
            if (dist[i][j]==INF) printf("%4s ", "INF");
            else printf("%4d ", dist[i][j]);
        }
        printf("\n");
    }
}

void floydWarshall(int dist[][4], int V) {
    for (int k=0;k<V;k++) {
        for (int i=0;i<V;i++) {
            for (int j=0;j<V;j++) {
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
            }
        }
        printf("After including vertex %d as intermediate:\n", k);
        printMatrix(dist, V);
    }
}

int main() {
    int V = 4;
    int dist[4][4] = {
        {0,   5,  INF, 10},
        {INF, 0,   3,  INF},
        {INF, INF, 0,   1},
        {INF, INF, INF, 0}
    };
    printf("Initial distance matrix:\n");
    printMatrix(dist, V);
    floydWarshall(dist, V);
    printf("Final shortest path matrix:\n");
    printMatrix(dist, V);
    return 0;
}

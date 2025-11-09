#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 10
#define E 20
#define INF 99999

char label(int v) {
    return 'A' + v;
}

void printPath(int next[V][V], int u, int v) {
    if (next[u][v] == -1) {
        printf("No path");
        return;
    }
    int cur = u;
    printf("%c", label(cur));
    while (cur != v) {
        cur = next[cur][v];
        printf(" -> %c", label(cur));
    }
}

void printSolution(int dist[V][V], int next[V][V]) {
    printf("\n\n");
    printf("==============================================================\n");
    printf("              모든 노드 쌍의   최단 경로 \n");
    printf("==============================================================\n");
    printf("(INF는 두 노드 사이에 경로가 없음을 의미)\n\n");
    for (int i = 0; i < V; i++) {
        for (int j = i + 1; j < V; j++) {
            printf("%c -> %c : distance = ", label(i), label(j));
            if (dist[i][j] == INF) {
                printf("INF, path = ");
                printPath(next, i, j);
                printf("\n");
            }
            else {
                printf("%d, path = ", dist[i][j]);
                printPath(next, i, j);
                printf("\n");
            }
        }
    }
}

void floydWarshall(int graph[V][V]) {
    int dist[V][V];
    int next[V][V];
    int i, j, k;

    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            dist[i][j] = graph[i][j];
            if (graph[i][j] < INF && i != j) {
                next[i][j] = j;
            }
            else {
                next[i][j] = -1;
            }
        }
    }

    for (k = 0; k < V; k++) {
        for (i = 0; i < V; i++) {
            if (dist[i][k] == INF) continue;
            for (j = 0; j < V; j++) {
                if (dist[k][j] == INF) continue;
                if (dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    next[i][j] = next[i][k];
                }
            }
        }
    }

    printSolution(dist, next);
}

int main() {
    int graph[V][V];
    int i, j;

    for (i = 0; i < V; i++) {
        for (j = 0; j < V; j++) {
            if (i == j) graph[i][j] = 0;
            else graph[i][j] = INF;
        }
    }

    srand((unsigned)time(NULL));
    printf("==============================================================\n");
    printf("            그래프 생성   (V=%d, E=%d)\n", V, E);
    printf("==============================================================\n");
    int edge_count = 0;
    while (edge_count < E) {
        int u = rand() % V;
        int v = rand() % V;
        int w = (rand() % 10) + 1;
        if (u == v || graph[u][v] != INF) continue;
        graph[u][v] = w;
        graph[v][u] = w;
        printf("Edge %2d: (%c, %c) weight = %d\n", edge_count + 1, label(u), label(v), w);
        edge_count++;
    }

    floydWarshall(graph);
    return 0;
}

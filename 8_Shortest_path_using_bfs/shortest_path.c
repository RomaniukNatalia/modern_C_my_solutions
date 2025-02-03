#include "shortest_path.h"

/* Function to find the shortest path from node start to node end */
void shortest_path(int **adj_matrix, int start, int end, int n) {
    bool *visited = (bool*)malloc(n * sizeof(bool));
    int *dist = (int*)malloc(n * sizeof(int));
    int *prev = (int*)malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        visited[i] = false;
        dist[i] = INT_MAX;
        prev[i] = -1;
    }

    queue q;
    initialize(&q);
    enqueue(start, &q);
    dist[start] = 0;

    while (!empty(&q)) {
        int node = dequeue(&q);
        visited[node] = true;
        for (int i = 0; i < n; i++) {
            if (adj_matrix[node][i] != INT_MAX && !visited[i]) {
                int new_dist = dist[node] + adj_matrix[node][i];
                if (new_dist < dist[i]) {
                    dist[i] = new_dist;
                    prev[i] = node;
                    enqueue(i, &q);
                }
            }
        }
    }

    // Print the shortest path
    if (dist[end] == INT_MAX) {
        printf("There is no path from %d to %d\n", start, end);
    } else {
        printf("The shortest distance from %d to %d is %d\n", start, end, dist[end]);
        printf("The path is: ");
        int node = end;
        while (node != -1) {
            printf("%d ", node);
            node = prev[node];
        }
        printf("\n");
    }

    free(visited);
    free(dist);
    free(prev);
}    
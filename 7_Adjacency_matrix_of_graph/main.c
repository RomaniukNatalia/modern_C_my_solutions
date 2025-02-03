#include "queue.h"
#include "bfs.h"

int main() {
    int n = 6; // Number of nodes
    int **adj_matrix = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        adj_matrix[i] = (int*)malloc(n * sizeof(int));
    }

    // Example graph
    int example[6][6] = {
        {0, 1, 1, 0, 0, 0},
        {1, 0, 1, 1, 0, 0},
        {1, 1, 0, 1, 0, 0},
        {0, 1, 1, 0, 1, 1},
        {0, 0, 0, 1, 0, 1},
        {0, 0, 0, 1, 1, 0}
    };
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            adj_matrix[i][j] = example[i][j];
        }
    }

    printf("BFS:\n");
    bfs(adj_matrix, 0, n);
    printf("\n\nConnected Components:\n");
    connected_components(adj_matrix, n);
    printf("\n\nSpanning Tree:\n");
    spanning_tree(adj_matrix, 0, n);

    for (int i = 0; i < n; i++) {
        free(adj_matrix[i]);
    }
    free(adj_matrix);

    return 0;
}

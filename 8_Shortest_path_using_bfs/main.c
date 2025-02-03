#include "queue.h"
#include "shortest_path.h"
//#include "bfs.h"

int main() {
    int n = 6; // Number of nodes
    int **adj_matrix = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        adj_matrix[i] = (int*)malloc(n * sizeof(int));
    }

    // Initialize adjacency matrix
    int SIZE_MAX = INT_MAX;
    adj_matrix[0][0] = 0; adj_matrix[0][1] = 7; adj_matrix[0][2] = 9; adj_matrix[0][3] = SIZE_MAX; adj_matrix[0][4] = SIZE_MAX; adj_matrix[0][5] = 14;
    adj_matrix[1][0] = 7; adj_matrix[1][1] = 0; adj_matrix[1][2] = 10; adj_matrix[1][3] = 15; adj_matrix[1][4] = SIZE_MAX; adj_matrix[1][5] = SIZE_MAX;
    adj_matrix[2][0] = 9; adj_matrix[2][1] = 10; adj_matrix[2][2] = 0; adj_matrix[2][3] = 11; adj_matrix[2][4] = SIZE_MAX; adj_matrix[2][5] = 2;
    adj_matrix[3][0] = SIZE_MAX; adj_matrix[3][1] = 15; adj_matrix[3][2] = 11; adj_matrix[3][3] = 0; adj_matrix[3][4] = 6; adj_matrix[3][5] = SIZE_MAX;
    adj_matrix[4][0] = SIZE_MAX; adj_matrix[4][1] = SIZE_MAX; adj_matrix[4][2] = SIZE_MAX; adj_matrix[4][3] = 6; adj_matrix[4][4] = 0; adj_matrix[4][5] = 9;
    adj_matrix[5][0] = 14; adj_matrix[5][1] = SIZE_MAX; adj_matrix[5][2] = 2; adj_matrix[5][3] = SIZE_MAX; adj_matrix[5][4] = 9; adj_matrix[5][5] = 0;

    int start_node = 0;
    int end_node = 3;

    shortest_path(adj_matrix, start_node, end_node, n);

    // Free allocated memory
    for (int i = 0; i < n; i++) {
        free(adj_matrix[i]);
    }
    free(adj_matrix);

    return 0;
}

// Output:
// The shortest distance from 0 to 4 is 20
// The path is: 4 5 2 0


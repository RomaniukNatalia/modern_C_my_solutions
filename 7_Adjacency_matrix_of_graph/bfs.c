#include "bfs.h"

/*This function receives the adjacency matrix, the starting node, and the number of nodes in the graph. 
The function should print the nodes in the order they are visited.
*/
void bfs(int **adj_matrix, int start, int n) {
    bool *visited = (bool*)malloc(n * sizeof(bool));
    for (int i = 0; i < n; i++) {
        visited[i] = false;
    }
    queue q;
    initialize(&q);
    enqueue(start, &q);
    visited[start] = true;
    while (!empty(&q)) {
        int node = dequeue(&q);
        printf("%d ", node);
        for (int i = 0; i < n; i++) {
            if (adj_matrix[node][i] && !visited[i]) {
                enqueue(i, &q);
                visited[i] = true;
            }
        }
    }
    free(visited);
}

/*Function should print the nodes of each connected component in the graph.*/
void connected_components(int **adj_matrix, int n) {
    bool *visited = (bool*)malloc(n * sizeof(bool));
    for (int i = 0; i < n; i++) {
        visited[i] = false;
    }
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            bfs(adj_matrix, i, n);
            printf("\n");
        }
    }
    free(visited);
}

/*Function should print the edges of the spanning tree starting from the given node.*/
void spanning_tree(int **adj_matrix, int start, int n) {
    bool *visited = (bool*)malloc(n * sizeof(bool));
    for (int i = 0; i < n; i++) {
        visited[i] = false;
    }
    queue q;
    initialize(&q);
    enqueue(start, &q);
    visited[start] = true;
    while (!empty(&q)) {
        int node = dequeue(&q);
        for (int i = 0; i < n; i++) {
            if (adj_matrix[node][i] && !visited[i]) {
                enqueue(i, &q);
                visited[i] = true;
                printf("Edge: %d - %d\n", node, i);
            }
        }
    }
    free(visited);
}


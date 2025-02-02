/*Challenge 7 (Adjacency matrix) . The adjacency matrix of a graph G is a matrix A that
holds a value true or false in element A[i][j] if there is an arc from node i to node j.
At this point, can you use an adjacency matrix to conduct a breadth-first search in a graph G?
Can you find connected components? Can you find a spanning tree?*/
/*The queue was used to implement a breadth-first search (BFS) algorithm for a graph. 
The graph is represented by an adjacency matrix. 
1) The function bfs receives the adjacency matrix, the starting node, and the number of nodes in the graph. 
The function should print the nodes in the order they are visited. 
2) The function connected_components should print the nodes of each connected component in the graph. 
3) The function spanning_tree should print the edges of the spanning tree starting from the given node. 
The graph is undirected and connected.
*/
//I've used my solution P489_Exercise25_P471_Queue_as_Linked_list from "A book on C" by Al Kelley and Ira Pohl
/*To compile use:
 gcc -o bfs bfs.c main.c queue.c
    ./bfs
 */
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

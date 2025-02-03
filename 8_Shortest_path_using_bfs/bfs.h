#ifndef BFS_H
#define BFS_H

#include "queue.h"

/* This function receives the adjacency matrix, the starting node, and the number of nodes in the graph.
   The function should print the nodes in the order they are visited. */
void bfs(int **adj_matrix, int start, int n);

/* Function should print the nodes of each connected component in the graph. */
void connected_components(int **adj_matrix, int n);

/* Function should print the edges of the spanning tree starting from the given node. */
void spanning_tree(int **adj_matrix, int start, int n);

/* Function to find the shortest path from node start to node end */
void shortest_path(int **adj_matrix, int start, int end, int n);

#endif

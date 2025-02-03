#ifndef SHORTEST_PATH_H
#define SHORTEST_PATH_H

#include <limits.h>
#include "queue.h"

/* Function to find the shortest path from node start to node end */
void shortest_path(int **adj_matrix, int start, int end, int n);

#endif
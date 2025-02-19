#include "union-find.h"

/*The function initializes the parent and size arrays for the Union-Find data structure. 
Each element is its own parent, and the size of each tree is initialized to 1.*/
void initialize(size_t parent[], size_t size[], size_t n) {
    for (size_t i = 0; i < n; ++i) {
        parent[i] = i;
        size[i] = 1;
    }
}

/*Finds the root of the tree containing the given element. 
Uses path compression to flatten the structure, making future queries faster.*/
size_t find(size_t parent[], size_t i) {
    if (parent[i] != i) {
        parent[i] = find(parent, parent[i]);
    }
    return parent[i];
}

/*The function unions the sets containing the two given elements. Uses the size of the trees 
to decide which tree should become the parent, ensuring the smaller tree is added 
under the root of the larger tree.*/
void union_sets(size_t parent[], size_t size[], size_t x, size_t y) {
    size_t root_x = find(parent, x);
    size_t root_y = find(parent, y);
    if (root_x != root_y) {
        if (size[root_x] < size[root_y]) {
            parent[root_x] = root_y;
            size[root_y] += size[root_x];
        } else {
            parent[root_y] = root_x;
            size[root_x] += size[root_y];
        }
    }
}
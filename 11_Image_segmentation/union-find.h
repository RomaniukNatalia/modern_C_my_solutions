#ifndef UNION_FIND_H
#define UNION_FIND_H
#include <stdlib.h>
#include <stdio.h>

/*The function initializes the parent and size arrays for the Union-Find data structure. 
Each element is its own parent, and the size of each tree is initialized to 1.*/
void initialize(size_t parent[], size_t size[], size_t n); 

/*Finds the root of the tree containing the given element. 
Uses path compression to flatten the structure, making future queries faster.*/
size_t find(size_t parent[], size_t i);

/*The function unions the sets containing the two given elements. Uses the size of the trees 
to decide which tree should become the parent, ensuring the smaller tree is added 
under the root of the larger tree.*/
void union_sets(size_t parent[], size_t size[], size_t x, size_t y);

#endif
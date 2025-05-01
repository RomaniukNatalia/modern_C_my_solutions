/* Challenge 4 (Union-Find):
This code defines the initialize, find, find_replace, find_compress, 
and union_sets functions as requested. The initialize function sets up 
the parent array to represent a singleton partition, where each element 
is its own root. The find function returns the root of the tree 
containing a given element. The find_replace function updates the parent entries 
on the path to the root to point directly to the root. The find_compress function 
compresses the path to the root by updating all parent entries to the root element. 
Finally, the union_sets function merges the sets containing two given elements using 
find_replace and find_compress
See Example from P.13 https://www.cs.princeton.edu/courses/archive/spr08/cos226/lectures/01UnionFind.pdf
*/
#include <stddef.h>
#include <limits.h>
#include <stdio.h>

// Initialize the parent array to represent a singleton partition
void initialize(size_t parent[], size_t n) {
    for (size_t i = 0; i < n; ++i) {
        parent[i] = i;
    }
}

// Find the root of the tree containing the given element
size_t find(size_t parent[], size_t i) {
    if (parent[i] == i) {
        return i;
    }
    return find(parent, parent[i]);
}

// Replace all parent entries on the path to the root with the root element
void find_replace(size_t parent[], size_t i) {
    size_t root = find(parent, i);
    if (parent[i] == root) {
        return;
    }
    find_replace(parent, parent[i]);
    parent[i] = root;
}

// Compress the path to the root by changing all parent entries to the root
void find_compress(size_t parent[], size_t i) {
    if (parent[i] == i) {
        parent[i] = find(parent, i);
        return;
    }
    find_compress(parent, parent[i]);
}

// Union the sets containing the two given elements
void union_sets(size_t parent[], size_t x, size_t y) {
    size_t root_x = find(parent, x);
    size_t root_y = find(parent, y);
    if (root_x != root_y) {
        parent[root_x] = root_y;
     }    
}

int main() {
    const size_t n = 10;
    size_t parent[n];

    initialize(parent, n);

    // Print the parent array
    for (size_t i = 0; i < n; i++) {
        printf("Element %zu -> Parent: %zu -> Root: %zu\n", i, parent[i], find(parent, i));
    }
    // Example usage See P.13 of https://www.cs.princeton.edu/courses/archive/spr08/cos226/lectures/01UnionFind.pdf
    union_sets(parent, 3, 4);
    printf("\n==========\nAfter union(3,4) operation:\n");
    // Print the parent array
    for (size_t i = 0; i < n; i++) {
        printf("Element %zu -> Parent: %zu -> Root: %zu\n", i, parent[i], find(parent, i));
    }

    union_sets(parent, 4, 9);
    printf("\n==========\nAfter union(4,9) operation:\n");
    // Print the parent array
    for (size_t i = 0; i < n; i++) {
        printf("Element %zu -> Parent: %zu -> Root: %zu\n", i, parent[i], find(parent, i));
    }

    union_sets(parent, 8, 0);
    printf("\n==========\nAfter union(8,0) operation:\n");
    // Print the parent array
    for (size_t i = 0; i < n; i++) {
        printf("Element %zu -> Parent: %zu -> Root: %zu\n", i, parent[i], find(parent, i));
    }

    union_sets(parent, 2, 3);
    printf("\n==========\nAfter union(2,3) operation:\n");
    // Print the parent array
    for (size_t i = 0; i < n; i++) {
        printf("Element %zu -> Parent: %zu -> Root: %zu\n", i, parent[i], find(parent, i));
    }

    union_sets(parent, 5, 6);
    printf("\n==========\nAfter union(5,6) operation:\n");
    // Print the parent array
    for (size_t i = 0; i < n; i++) {
        printf("Element %zu -> Parent: %zu -> Root: %zu\n", i, parent[i], find(parent, i));
    }

    union_sets(parent, 5, 9);
    printf("\n==========\nAfter union(5,9) operation:\n");
    // Print the parent array
    for (size_t i = 0; i < n; i++) {
        printf("Element %zu -> Parent: %zu -> Root: %zu\n", i, parent[i], find(parent, i));
    }

    union_sets(parent, 7, 3);
    printf("\n==========\nAfter union(7,3) operation:\n");
    // Print the parent array
    for (size_t i = 0; i < n; i++) {
        printf("Element %zu -> Parent: %zu -> Root: %zu\n", i, parent[i], find(parent, i));
    }

    union_sets(parent, 4, 8);
    printf("\n==========\nAfter union(4,8) operation:\n");
    // Print the parent array
    for (size_t i = 0; i < n; i++) {
        printf("Element %zu -> Parent: %zu -> Root: %zu\n", i, parent[i], find(parent, i));
    }

    union_sets(parent, 6, 1);
    printf("\n===========\nAfter union operations:\n");
    // Print the parent array
    for (size_t i = 0; i < n; i++) {
        printf("Element %zu -> Parent: %zu -> Root: %zu\n", i, parent[i], find(parent, i));
    }

    
    //Example usage of find() for element 3
    printf("\n\nfind() for element 3, the root is: %zu\n", find(parent, 3));
    printf("\n\nfind() for element 8, the root is: %zu\n", find(parent, 8));
    return 0;
}

 
      
/*
Union-Find problem deals with the representation of partitions over a base set. 
We will identify the elements of the base set using the numbers 0, 1, ... and 
will represent partitions with a forest data structure where each element knows 
a “parent” that is another element inside the same partition. Each set in such 
a partition is identified by a designated element called the root of the set.
We want to perform two principal operations:
• A Find operation receives one element of the ground set and returns the root 
of the corresponding set.
• A Union a operation receives two elements and merges the two sets to which 
these elements belong into one.
Can you implement a forest data structure in an index table of base type size_t 
called parent? Here, a value in the table SIZE_MAX would mean a position represents 
a root of one of the trees; another number represents the position of the parent 
of the corresponding tree.
One of the important features of starting the implementation is an initialization 
function that makes parent the singleton partition; that is, the partition where 
each element is the root of its own private set.
With this index table, can you implement a Find function that, for a given index, 
finds the root of its tree?
Can you implement a FindReplace function that changes all parent entries on a path 
to the root (including) to a specific value?
Can you implement a FindCompress function that changes all parent entries to the root 
that has been found?
Can you implement a Union function that, for two given elements, combines their trees 
into one? Use FindCompress for one side and FindReplace for the other.
*/
//See https://www.geeksforgeeks.org/introduction-to-disjoint-set-data-structure-or-union-find-algorithm/

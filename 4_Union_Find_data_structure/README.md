**Challenge 4 (Union-Find).** *The Union-Find problem deals with the representation of partitions over a base set. We will identify the elements of the base set using the numbers `0, 1, ...` and will represent partitions with a forest data structure where each element knows a “`parent`” that is another element inside the same partition. Each set in such a partition is identified by a designated element called the root of the set.*

*We want to perform two principal operations:*
- *A **`Find`** operation receives one element of the ground set and returns the root of the corresponding set.*
- *A **`Union`** a operation receives two elements and merges the two sets to which these elements belong into one.*

*Can you implement a forest data structure in an index table of base type **`size_t`** called `parent`? Here, a value in the table **`SIZE_MAX`** would mean a position represents a root of one of the trees; another number represents the position of the `parent` of the corresponding tree. One of the important features of starting the implementation is an initialization function that makes `parent` the singleton partition; that is, the partition where each element is the root of its own private set.*

*With this index table, can you implement a Find function that, for a given index, finds the root of its tree?*

*Can you implement a **`FindReplace`** function that changes all `parent` entries on a path to the root (including) to a specific value?*

*Can you implement a **`FindCompress`** function that changes all `parent` entries to the root that has been found?*

*Can you implement a **`Union`** function that, for two given elements, combines their trees into one? Use **`FindCompress`** for one side and **`FindReplace`** for the other.*

# Union-Find Data Structures in C

This repository contains a unified implementation of the Union-Find (disjoint-set) data structure along with two example programs. Both examples demonstrate the same core functionality of the data structure but use different sequences of union operations inspired by classic examples from **Princeton's COS226 lectures**.

Union-Find is a powerful structure for managing partitions of a set. Each element in the base set is initially in its own subset (a singleton partition). The structure efficiently supports two primary operations:

- **Find:** Determine which subset a particular element belongs to (i.e., find the "root" or representative of the set).
- **Union:** Merge two subsets into a single subset.

The implementation provides these functions:

<<<<<<< HEAD
- **`initialize`**  
  Sets up an array so that each element is its own parent, representing a singleton partition.

- **`find`**  
  Recursively locates and returns the representative (root) of the set containing a given element.

- **`find_replace`**  
  Walks the path up to the root and updates all entries so that they point directly to the root. This effectively flattens the tree along that path.

- **`find_compress`**  
  Similarly compresses the path from a given element to its root by updating the intermediate pointers, reducing future lookup times.

- **`union_sets`**  
  Merges the subsets containing two elements by linking their roots. Depending on the union sequence, path compression techniques help keep the trees shallow. This implementation uses a combination of `find_replace` and an optional `find_compress` to keep the trees short.


=======
- **`void initialize(size_t parent[], size_t n)`**  
  Sets up an array so that each element is its own parent, representing a singleton partition.

- **`size_t find(size_t parent[], size_t i)`**  
  Recursively locates and returns the representative (root) of the set containing a given element.

- **`void find_replace(size_t parent[], size_t i)`**  
  Walks the path up to the root and updates all entries so that they point directly to the root. This effectively flattens the tree along that path.

- **`void find_compress(size_t parent[], size_t i)`**  
  Similarly compresses the path from a given element to its root by updating the intermediate pointers, reducing future lookup times.

- **`void union_sets(size_t parent[], size_t x, size_t y)`**  
  Merges the subsets containing two elements by linking their roots. Depending on the union sequence, path compression techniques help keep the trees shallow. This implementation uses a combination of `find_replace` and an optional `find_compress` to keep the trees short.

>>>>>>> 36bb1c3a781efb1460eb2b439de84c69cea2d26d
## Files Overview

### 1. 4_Union_Find_data_structure_8.c

The code prints the initial state of the parent array, applies a series of union operations (as illustrated in Example P.8 of Princeton's lecture notes), and then prints the updated arrays to illustrate how the disjoint sets merge over time.

For additional context, refer to [Example P.8 from Princeton's lectures](https://www.cs.princeton.edu/courses/archive/spr08/cos226/lectures/01UnionFind.pdf).


This example demonstrates the usage of the Union-Find implementation with union operations patterned after [Example P.8 from Princeton COS226](https://www.cs.princeton.edu/courses/archive/spr08/cos226/lectures/01UnionFind.pdf) from Princeton's lectures. In this file:
- The program initializes the parent array, prints its initial state, and then performs a series of union operations that mimic the structure illustrated in Example P.8.
- After performing unions (e.g., merging groups like `(6---5---1)`, `(2---3---4)` and `(0---8)`), the program prints the state of the parent array, showing how the sets update after each operation.
- The code includes additional calls to the `find` function to illustrate how the representative of a set is determined after path compressions.

Let the subset {0, 1, .. 9} be represented as below and find() is called
for element 3.
<<<<<<< HEAD
=======
```plaintext
>>>>>>> 36bb1c3a781efb1460eb2b439de84c69cea2d26d
             9
         /   |   \  
        4    5    6
       /         /  \
      0         7    8
     /        
    3
   / \         
  1   2
<<<<<<< HEAD
When find() is called for 3, we traverse up and find 9 as representative
of this subset. With path compression, we also make 3 and 0 as the child of 9 so 
that when find() is called next time for 0, 1, 2 or 3, the path to root is reduced.
=======
```
When find() is called for 3, we traverse up and find 9 as representative
of this subset. With path compression, we also make 3 and 0 as the child of 9 so 
that when find() is called next time for 0, 1, 2 or 3, the path to root is reduced.
```plaintext
>>>>>>> 36bb1c3a781efb1460eb2b439de84c69cea2d26d

        --------9-------
      /   /    /  \      \
     0   4    5    6       3 
                  /  \    /  \
                 7    8   1   2
<<<<<<< HEAD
*/
=======
```
>>>>>>> 36bb1c3a781efb1460eb2b439de84c69cea2d26d

### 2. 4_Union_Find_data_structure_13.c

This version follows the style and structure similar to [Example P.13 from Princeton's lectures](https://www.cs.princeton.edu/courses/archive/spr08/cos226/lectures/01UnionFind.pdf).

This example uses the same basic Union-Find implementation but follows a different union order, inspired by [Example P.13 from Princeton's lectures](https://www.cs.princeton.edu/courses/archive/spr08/cos226/lectures/01UnionFind.pdf). In this file:
- The parent array is initialized for a base set of 10 elements.
- A series of union operations are performed in a different order (e.g., `union_sets(3,4)`, `union_sets(4,9)`, `union_sets(8,0)`, etc.) to illustrate alternative merging strategies.
- After each significant union action, the state of the parent array is printed to show how the underlying tree structure evolves.
- The example concludes with calls to `find` to verify the final representative of specific elements.

## How to Compile and Run

You can compile each file with a C compiler (e.g., GCC). For example:

- For the first implementation:
  ```bash
  gcc -o unionfind8 4_Union_Find_data_structure_8.c
  ./unionfind8
  ```

- For the second implementation:
  ```bash
  gcc -o unionfind13 4_Union_Find_data_structure_13.c
  ./unionfind13
  ```

No additional libraries are required as the code relies solely on standard C libraries.

## Output

Each program prints out the state of the parent array before and after performing union operations, along with example calls to the `find` function to display the current roots.

### 1. 4_Union_Find_data_structure_8.c
```bash
Element 0 -> Parent: 0 -> Root: 0
Element 1 -> Parent: 1 -> Root: 1
Element 2 -> Parent: 2 -> Root: 2
Element 3 -> Parent: 3 -> Root: 3
Element 4 -> Parent: 4 -> Root: 4
Element 5 -> Parent: 5 -> Root: 5
Element 6 -> Parent: 6 -> Root: 6
Element 7 -> Parent: 7 -> Root: 7
Element 8 -> Parent: 8 -> Root: 8


After union operations:
Element 0 -> Parent: 8 -> Root: 8
Element 1 -> Parent: 1 -> Root: 1
Element 2 -> Parent: 3 -> Root: 7
Element 3 -> Parent: 4 -> Root: 7
Element 4 -> Parent: 7 -> Root: 7
Element 5 -> Parent: 1 -> Root: 1
Element 6 -> Parent: 5 -> Root: 1
Element 7 -> Parent: 7 -> Root: 7
Element 8 -> Parent: 8 -> Root: 8


After union(4,8) operation:
Element 0 -> Parent: 8 -> Root: 8
Element 1 -> Parent: 1 -> Root: 1
Element 2 -> Parent: 3 -> Root: 8
Element 3 -> Parent: 4 -> Root: 8
Element 4 -> Parent: 7 -> Root: 8
Element 5 -> Parent: 1 -> Root: 1
Element 6 -> Parent: 5 -> Root: 1
Element 7 -> Parent: 8 -> Root: 8
Element 8 -> Parent: 8 -> Root: 8


find() for element 3, the root is: 8


find() for element 8, the root is: 8
```

### 2. 4_Union_Find_data_structure_13.c
```bash
Element 0 -> Parent: 0 -> Root: 0
Element 1 -> Parent: 1 -> Root: 1
Element 2 -> Parent: 2 -> Root: 2
Element 3 -> Parent: 3 -> Root: 3
Element 4 -> Parent: 4 -> Root: 4
Element 5 -> Parent: 5 -> Root: 5
Element 6 -> Parent: 6 -> Root: 6
Element 7 -> Parent: 7 -> Root: 7
Element 8 -> Parent: 8 -> Root: 8
Element 9 -> Parent: 9 -> Root: 9

==========
After union(3,4) operation:
Element 0 -> Parent: 0 -> Root: 0
Element 1 -> Parent: 1 -> Root: 1
Element 2 -> Parent: 2 -> Root: 2
Element 3 -> Parent: 4 -> Root: 4
Element 4 -> Parent: 4 -> Root: 4
Element 5 -> Parent: 5 -> Root: 5
Element 6 -> Parent: 6 -> Root: 6
Element 7 -> Parent: 7 -> Root: 7
Element 8 -> Parent: 8 -> Root: 8
Element 9 -> Parent: 9 -> Root: 9

==========
After union(4,9) operation:
Element 0 -> Parent: 0 -> Root: 0
Element 1 -> Parent: 1 -> Root: 1
Element 2 -> Parent: 2 -> Root: 2
Element 3 -> Parent: 4 -> Root: 9
Element 4 -> Parent: 9 -> Root: 9
Element 5 -> Parent: 5 -> Root: 5
Element 6 -> Parent: 6 -> Root: 6
Element 7 -> Parent: 7 -> Root: 7
Element 8 -> Parent: 8 -> Root: 8
Element 9 -> Parent: 9 -> Root: 9

==========
After union(8,0) operation:
Element 0 -> Parent: 0 -> Root: 0
Element 1 -> Parent: 1 -> Root: 1
Element 2 -> Parent: 2 -> Root: 2
Element 3 -> Parent: 4 -> Root: 9
Element 4 -> Parent: 9 -> Root: 9
Element 5 -> Parent: 5 -> Root: 5
Element 6 -> Parent: 6 -> Root: 6
Element 7 -> Parent: 7 -> Root: 7
Element 8 -> Parent: 0 -> Root: 0
Element 9 -> Parent: 9 -> Root: 9

==========
After union(2,3) operation:
Element 0 -> Parent: 0 -> Root: 0
Element 1 -> Parent: 1 -> Root: 1
Element 2 -> Parent: 9 -> Root: 9
Element 3 -> Parent: 4 -> Root: 9
Element 4 -> Parent: 9 -> Root: 9
Element 5 -> Parent: 5 -> Root: 5
Element 6 -> Parent: 6 -> Root: 6
Element 7 -> Parent: 7 -> Root: 7
Element 8 -> Parent: 0 -> Root: 0
Element 9 -> Parent: 9 -> Root: 9

==========
After union(5,6) operation:
Element 0 -> Parent: 0 -> Root: 0
Element 1 -> Parent: 1 -> Root: 1
Element 2 -> Parent: 9 -> Root: 9
Element 3 -> Parent: 4 -> Root: 9
Element 4 -> Parent: 9 -> Root: 9
Element 5 -> Parent: 6 -> Root: 6
Element 6 -> Parent: 6 -> Root: 6
Element 7 -> Parent: 7 -> Root: 7
Element 8 -> Parent: 0 -> Root: 0
Element 9 -> Parent: 9 -> Root: 9

==========
After union(5,9) operation:
Element 0 -> Parent: 0 -> Root: 0
Element 1 -> Parent: 1 -> Root: 1
Element 2 -> Parent: 9 -> Root: 9
Element 3 -> Parent: 4 -> Root: 9
Element 4 -> Parent: 9 -> Root: 9
Element 5 -> Parent: 6 -> Root: 9
Element 6 -> Parent: 9 -> Root: 9
Element 7 -> Parent: 7 -> Root: 7
Element 8 -> Parent: 0 -> Root: 0
Element 9 -> Parent: 9 -> Root: 9

==========
After union(7,3) operation:
Element 0 -> Parent: 0 -> Root: 0
Element 1 -> Parent: 1 -> Root: 1
Element 2 -> Parent: 9 -> Root: 9
Element 3 -> Parent: 4 -> Root: 9
Element 4 -> Parent: 9 -> Root: 9
Element 5 -> Parent: 6 -> Root: 9
Element 6 -> Parent: 9 -> Root: 9
Element 7 -> Parent: 9 -> Root: 9
Element 8 -> Parent: 0 -> Root: 0
Element 9 -> Parent: 9 -> Root: 9

==========
After union(4,8) operation:
Element 0 -> Parent: 0 -> Root: 0
Element 1 -> Parent: 1 -> Root: 1
Element 2 -> Parent: 9 -> Root: 0
Element 3 -> Parent: 4 -> Root: 0
Element 4 -> Parent: 9 -> Root: 0
Element 5 -> Parent: 6 -> Root: 0
Element 6 -> Parent: 9 -> Root: 0
Element 7 -> Parent: 9 -> Root: 0
Element 8 -> Parent: 0 -> Root: 0
Element 9 -> Parent: 0 -> Root: 0

===========
After union operations:
Element 0 -> Parent: 1 -> Root: 1
Element 1 -> Parent: 1 -> Root: 1
Element 2 -> Parent: 9 -> Root: 1
Element 3 -> Parent: 4 -> Root: 1
Element 4 -> Parent: 9 -> Root: 1
Element 5 -> Parent: 6 -> Root: 1
Element 6 -> Parent: 9 -> Root: 1
Element 7 -> Parent: 9 -> Root: 1
Element 8 -> Parent: 0 -> Root: 1
Element 9 -> Parent: 0 -> Root: 1


find() for element 3, the root is: 1


find() for element 8, the root is: 1
```

## Background and References

The Union-Find data structure is widely used in applications such as network connectivity, image processing, and algorithms like Kruskal’s Minimum Spanning Tree. Using path compression (and union by rank in more sophisticated implementations) can significantly improve the efficiency of these operations.

For a detailed explanation and further study:
- [Princeton COP226 Lectures on Union-Find](https://www.cs.princeton.edu/courses/archive/spr08/cos226/lectures/01UnionFind.pdf)
- [Introduction to Disjoint Set Data Structures on GeeksforGeeks](https://www.geeksforgeeks.org/introduction-to-disjoint-set-data-structure-or-union-find-algorithm/)


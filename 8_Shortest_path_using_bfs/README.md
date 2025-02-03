**Challenge 8 (Shortest path).** *Extend the idea of an adjacency matrix of a graph G to a distance matrix D that holds the distance when going from point i to point j. Mark the absence of a direct arc with a very large value, such as SIZE_MAX.
Can you find the shortest path between two nodes x and y given as an input?*

This code leverages the queue implementation to perform a BFS-based approach for finding the shortest path between two nodes in the graph.

The adjacency matrix for the larger example with 6 nodes:
```
    0   1   2   3   4   5
0 [ 0   7   9   ∞   ∞  14 ]
1 [ 7   0  10  15   ∞   ∞ ]
2 [ 9  10   0  11   ∞   2 ]
3 [ ∞  15  11   0   6   ∞ ]
4 [ ∞   ∞   ∞   6   0   9 ]
5 [ 14  ∞   2   ∞   9   0 ]
```
In this matrix:
1) The rows and columns represent the nodes (0 to 5).
2) The values represent the distances between nodes.
3) "∞" (infinity) indicates that there is no direct arc between the nodes.
Here's how the graph looks in terms of connections:
0) Node 0 is connected to nodes 1, 2, and 5 with distances 7, 9, and 14 respectively.
1) Node 1 is connected to nodes 0, 2, and 3 with distances 7, 10, and 15 respectively.
2) Node 2 is connected to nodes 0, 1, 3, and 5 with distances 9, 10, 11, and 2 respectively.
3) Node 3 is connected to nodes 1, 2, and 4 with distances 15, 11, and 6 respectively.
4) Node 4 is connected to nodes 3 and 5 with distances 6 and 9 respectively.
5) Node 5 is connected to nodes 0, 2, and 4 with distances 14, 2, and 9 respectively.

This visual representation should help to understand the connections and distances between the nodes in the graph:
```
                 0   
              /  |  \
            (7) (9) (14)
           /     |     \
          /      |      \
        1--(10)--2--(2)--5
         |      /        |
       (15)   (11)      (9)
         |   /          /
         |  /          /
          3 ---(6)--- 4
```
In this graph, each number in parentheses represents the weight (distance) of the edge connecting the nodes.

I've used my solutions [7_Adjacency_matrix_of_graph](https://github.com/RomaniukNatalia/modern_C_my_solutions/tree/main/7_Adjacency_matrix_of_graph) and [Ch_10_Structures_and_List_Processing/P489_Exercise25_P471_Queue_as_Linked_list](https://github.com/RomaniukNatalia/a-book-on-C-my-solutions/tree/main/Ch_10_Structures_and_List_Processing/P489_Exercise25_P471_Queue_as_Linked_list) from ***"A book on C" by Al Kelley and Ira Pohl***

To compile use:
```
gcc -o shortest_path bfs.c main.c queue.c shortest_path.c
./shortest-path
 

**Challenge 7 (Adjacency matrix).** *The adjacency matrix of a graph G is a matrix A that
holds a value true or false in element A[i][j] if there is an arc from node i to node j.
At this point, can you use an adjacency matrix to conduct a breadth-first search in a graph G?
Can you find connected components? Can you find a spanning tree?*

The queue was used to implement a breadth-first search (BFS) algorithm for a graph. 
The graph is represented by an adjacency matrix. 
[1] The function **bfs** receives the adjacency matrix, the starting node, and the number of nodes in the graph. 
The function should print the nodes in the order they are visited. 
[2] The function **connected_components** should print the nodes of each connected component in the graph. 
[3] The function **spanning_tree** should print the edges of the spanning tree starting from the given node. 
The graph is undirected and connected.

I've used my solution [Ch_10_Structures_and_List_Processing/P489_Exercise25_P471_Queue_as_Linked_list](https://github.com/RomaniukNatalia/a-book-on-C-my-solutions/tree/main/Ch_10_Structures_and_List_Processing/P489_Exercise25_P471_Queue_as_Linked_list) from ***"A book on C" by Al Kelley and Ira Pohl***

To compile use:
```
gcc -o bfs bfs.c main.c queue.c
./bfs
 

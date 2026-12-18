# DSA Assignment

This folder contains my C++ work for AVL tree insertion, BFS and DFS.

## Files
- `avl_insertion.cpp` – inserts values into an AVL tree and balances it when needed.
- `bfs.cpp` – uses a queue to carry out Breadth-First Search.
- `dfs.cpp` – uses recursion to carry out Depth-First Search.

## Running the programs
Compile each file with a C++ compiler that supports C++11 or later:

```bash
g++ -std=c++11 avl_insertion.cpp -o avl
./avl

g++ -std=c++11 bfs.cpp -o bfs
./bfs

g++ -std=c++11 dfs.cpp -o dfs
./dfs
```

For BFS and DFS, enter the number of vertices, the number of edges, each edge, and the starting vertex. Vertices are numbered from `0` to `V-1`. The programs currently treat the graph as undirected. For a directed graph, remove the line that adds the reverse edge.

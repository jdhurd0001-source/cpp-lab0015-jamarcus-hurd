# Graph Theory Laboratory

## Objective

This lab implements a directed graph with adjacency-list storage and supports vertex/edge management, graph traversals, connectivity checks, and weighted shortest paths.

## Implementation

- `addVertex` inserts a vertex once into the unordered adjacency map.
- `addEdge` creates missing endpoint vertices, rejects duplicate directed edges, and stores the edge weight.
- `removeVertex` removes the vertex and every outgoing or incoming edge.
- `removeEdge` removes one directed edge and its weight.
- `bfs` uses a queue and visited set.
- `dfs` uses a stack and visited set.
- `hasPath` performs a directed reachability search.
- `shortestPath` uses Dijkstra's algorithm for nonnegative weights and Bellman-Ford for graphs containing negative weights.

## Adjacency lists

An adjacency list stores each vertex with only its outgoing neighbors. It is therefore efficient for sparse graphs: $O(V + E)$ space instead of the $O(V^2)$ space required by an adjacency matrix. Edge and vertex lookup uses an average of $O(1)$ hash-table time for individual members, while scanning a vertex's neighbors or edge list takes $O(\deg(v))$ or $O(E)$ respectively.

## Traversal complexity

BFS and DFS each visit each reachable vertex and scan its outgoing adjacency list once. Their time complexity is $O(V + E)$ on the reachable subgraph and their auxiliary space complexity is $O(V)$.

BFS discovers vertices in increasing shortest-hop order. DFS follows branches deeply before backtracking. Both traverse in lexicographic neighbor order because neighbor lists are kept sorted.

## Connectivity and shortest paths

Path detection only needs graph reachability, so it is $O(V + E)$ and does not consider edge weights. A shortest-path calculation must compare alternative routes and account for weights. Dijkstra's algorithm with a binary priority queue takes $O((V + E)\log V)$ for nonnegative weights. The Bellman-Ford fallback takes $O(VE)$, making it slower but able to handle negative edge weights.

## Scaling and weighted graphs

Adjacency lists scale better than matrices as a sparse network grows. Realistic weighted graphs include road networks, where edge weight may represent travel time or distance, and communication networks, where weight may represent latency or cost.

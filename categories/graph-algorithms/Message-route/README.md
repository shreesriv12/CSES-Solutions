# Message Route

**CSES link:** https://cses.fi/problemset/task/1667
**Category:** graph-algorithms
**Tags:** bfs, shortest-path, unweighted-graph, path-reconstruction

## Problem summary

Given n computers and m connections (an undirected, unweighted graph), determine whether computer 1
can reach computer n. If reachable, output the minimum number of computers on such a route, and one
example route achieving that minimum.

## Intuition

This is structurally identical to Labyrinth — fewest "hops" in an unweighted graph is BFS's exact
use case, since BFS discovers nodes in strictly increasing distance order from the source. The graph
here is a general adjacency list instead of a grid, but the algorithm is the same: BFS from node 1,
track each node's parent (the node it was first discovered from), stop when node n is reached, then
walk backward through parents to reconstruct the route.

## Approach

1. Read n computers and m connections into an adjacency list (undirected: add both directions).
2. BFS from node 1: mark it visited, push it onto the queue.
3. Pop nodes one at a time; for each unvisited neighbor, mark it visited, record its parent as the
   current node, and push it. Break early once node n is popped.
4. If node n was never visited, no route exists → print `IMPOSSIBLE`.
5. Otherwise, reconstruct the path by starting at n and following `parent[i]` back until hitting -1
   (node 1's parent), collecting nodes along the way, then reversing to get start-to-end order.
6. Print the path length (number of computers) followed by the path itself.

## Complexity

- **Time:** O(n + m) — standard BFS complexity: every node is enqueued once, every edge is examined
  at most twice (once from each endpoint). Path reconstruction afterward is O(path length) ≤ O(n).
- **Space:** O(n + m) — adjacency list is O(m) (O(2m) for undirected edges), plus O(n) each for
  `vis`, `parent`, and the queue.

## Code

See [`solution.cpp`](./solution.cpp).

## Edge cases considered

- n = 2 with a direct edge — shortest path is trivially `1 2`, length 2.
- No path exists between 1 and n — handled by checking `vis[n]` after BFS completes, printing
  `IMPOSSIBLE`.
- Disconnected components not containing node 1 or n at all — BFS from 1 simply never reaches
  those nodes, doesn't affect correctness.

## Notes / gotchas

- Multiple shortest paths can exist; CSES accepts any valid one, so the exact sequence of node
  numbers doesn't need to match a reference output — only the correct length and a valid path.
- `parent[1]` is initialized to -1 and used as the loop's stopping condition (`i != -1`) during
  reconstruction — this only works because node 1 (the source) is guaranteed to never legitimately
  have a parent of -1 assigned to it by BFS itself, so the sentinel doesn't collide with a real node.
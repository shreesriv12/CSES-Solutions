# Shortest Routes I

**CSES link:** https://cses.fi/problemset/task/1671
**Category:** graph-algorithms
**Tags:** dijkstra, shortest-path, priority-queue, weighted-directed-graph

## Problem summary

Given n cities and m one-way weighted flights (all weights positive, up to 1e9), find the shortest
route length from city 1 to every other city. It's guaranteed every city is reachable from city 1.

## Intuition

Unlike Message Route / Labyrinth (unweighted, so BFS suffices), edges here have positive weights —
"fewest hops" no longer means "shortest total distance," since a 1-hop route of weight 100 can be
worse than a 3-hop route of weight 10. This is exactly **Dijkstra's algorithm**'s use case: single-
source shortest paths with non-negative edge weights.

The core idea: always finalize the closest not-yet-finalized node next. A min-priority-queue keyed
on current best-known distance efficiently gives "which unfinalized node is currently closest" at
each step, and relaxing (`dist[u] + weight < dist[v]`) all its outgoing edges whenever a shorter
route to it is found propagates improvements outward.

## Approach

1. Read n, m and build a directed weighted adjacency list (`a -> b` with weight `c`; note flights
   are one-way, so only one direction is added per edge — unlike the undirected BFS problems).
2. Initialize `dist[]` to infinity for all nodes except `dist[1] = 0`.
3. Min-heap priority queue, ordered by distance, starts with `(0, 1)`.
4. Standard Dijkstra loop: pop the closest node; if its popped distance is stale (larger than the
   current best known `dist[node]` — meaning a better route was already found since this entry was
   pushed), skip it. Otherwise relax every outgoing edge: if going through this node improves a
   neighbor's distance, update it and push the improved distance onto the heap.
5. After the queue empties, `dist[]` holds shortest distances to every reachable city; print them
   in order 1..n.

## Complexity

- **Time:** O((n + m) log n) — each edge can trigger at most one relaxation-and-push, giving up to
  O(m) heap pushes, each O(log n); the stale-entry check keeps the total work bounded even though
  the same node may be pushed multiple times.
- **Space:** O(n + m) — adjacency list is O(m), `dist[]` is O(n), and the priority queue holds at
  most O(m) entries in the worst case.

## Code

See [`solution.cpp`](./solution.cpp).

## Edge cases considered

- Multiple edges between the same pair of cities with different weights (e.g. test case example has
  two edges `1 -> 3` with weights 2 and 4) — Dijkstra naturally picks whichever gives the shorter
  path, no special handling needed since both edges just get relaxed independently.
- n = 1 (single city, self-loop) — `dist[1] = 0` printed directly, loop over neighbors doesn't
  change anything.
- Very large edge weights (up to 1e9) with long chains (up to ~1e5 edges) — total distance can
  approach 1e9 × 1e5 = 1e14, safely within `long long` range; this is exactly why `ll`/`INF = 4e18`
  is used instead of `int`, which would overflow.

## Notes / gotchas

- **The stale-entry check (`if (wt > dist[node]) continue;`) is essential**, not optional — since
  a node can be pushed onto the priority queue multiple times (once per relaxation that improves its
  distance), popping an outdated entry and processing it again would do redundant (and potentially
  incorrect, if edges were re-relaxed with an already-improved distance) work. Skipping stale pops
  keeps each node's outgoing edges relaxed effectively once, preserving the O((n+m) log n) bound.
- Graph is **directed** — edges are added in only one direction (`adj[a].push_back({b, c})`), unlike
  the undirected graphs in Building Roads / Message Route / Building Teams / Round Trip. Mixing this
  up (accidentally adding both directions) would silently solve a different, easier problem.
- `INF = 4e18` is chosen comfortably larger than any possible real distance (which maxes out around
  1e14, see above) while still fitting in a `long long` without risk of overflow during comparisons
  or updates.
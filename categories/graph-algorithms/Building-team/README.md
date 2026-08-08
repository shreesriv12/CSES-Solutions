# Building Teams

**CSES link:** https://cses.fi/problemset/task/1668
**Category:** graph-algorithms
**Tags:** bfs, bipartite-graph, graph-coloring

## Problem summary

Given n pupils and m friendship pairs, split all pupils into two teams so that no two friends end
up on the same team. Print the team assignment (1 or 2) for each pupil, or `IMPOSSIBLE` if no valid
split exists.

## Intuition

"Split into two groups so connected nodes never share a group" is exactly the definition of a
**bipartite graph check** — a graph is bipartite if and only if it can be 2-colored such that no
edge connects two same-colored nodes. So the problem reduces to: 2-color the friendship graph via
BFS, and if at any point an edge is found connecting two nodes already assigned the *same* color,
the graph isn't bipartite and no valid split exists.

The graph may be disconnected (not all pupils are friends with anyone in the same component), so
every unvisited node needs to start its own BFS — a lone pupil or an isolated cluster still needs a
team assignment, and 2-coloring is checked independently per component since components can't
conflict with each other.

## Approach

1. Read n pupils and m friendships into an adjacency list (undirected).
2. `teams[i]` holds 0 (unassigned), 1, or 2. Loop over every pupil 1..n; skip if already assigned
   (already visited via BFS from an earlier component).
3. For each unvisited pupil, start BFS: assign it team 1, then for each neighbor popped, if
   unassigned, give it the *opposite* team (`3 - teams[u]`, since teams are 1 and 2) and enqueue it.
4. If a neighbor is already assigned and matches the current node's team, that's a same-team
   friendship — immediately print `IMPOSSIBLE` and stop.
5. If BFS completes for every component without conflict, print each pupil's team assignment.

## Complexity

- **Time:** O(n + m) — standard BFS/2-coloring over the whole graph: every node is visited once,
  every edge examined at most twice (once from each endpoint).
- **Space:** O(n + m) — adjacency list plus the `teams` array and BFS queue.

## Code

See [`solution.cpp`](./solution.cpp).

## Edge cases considered

- Disconnected graph (isolated pupils, multiple separate friend clusters) — the outer loop starts a
  fresh BFS for every unvisited pupil, so isolated components are each colored independently.
- Odd-length cycle in the friendship graph (e.g. a 3-cycle or 5-cycle) — correctly detected as
  `IMPOSSIBLE`, since odd cycles are never 2-colorable.
- A single pupil with no friends (n=1 or an isolated node) — trivially assigned team 1, no conflict
  possible.

## Notes / gotchas

- `3 - teams[u]` is a compact way to flip between 1 and 2 (3-1=2, 3-2=1) without an if/else — clean
  as long as team labels stay fixed at exactly 1 and 2.
- Any valid bipartition is accepted, not a specific one — which side gets labeled "1" vs "2" for a
  given component depends only on which pupil the BFS started from within that component, and CSES
  accepts either labeling.
- Checking `teams[u] == teams[v]` only catches a conflict when the neighbor was already visited;
  since BFS processes each edge from both directions eventually, a genuine conflict is always caught
  even if the first pass over one direction doesn't happen to hit it first.
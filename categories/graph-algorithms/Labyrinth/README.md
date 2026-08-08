# Labyrinth

**CSES link:** https://cses.fi/problemset/task/1193
**Category:** graph-algorithms
**Tags:** bfs, shortest-path, grid, path-reconstruction

## Problem summary

Given an n×m grid with walls (`#`), floor (`.`), a start `A`, and an end `B`, determine whether a
path exists from A to B moving up/down/left/right through floor cells. If it exists, output the
length of the *shortest* such path and one valid sequence of moves (`L`/`R`/`U`/`D`) that achieves it.

## Intuition

"Shortest path" on an unweighted grid is the signal for BFS, not DFS — BFS explores cells in
increasing order of distance from the source, so the first time B is reached, that's guaranteed to
be via a shortest path. DFS would find *a* path but not necessarily the shortest one.

The twist beyond plain Counting-Rooms-style flood fill is that we also need to *reconstruct* the
path, not just know it exists. That means each cell needs to remember which direction it was
reached from, so we can walk backward from B to A once the search finishes.

## Approach

1. Scan the grid to find A's coordinates (BFS source) and B's coordinates (target).
2. Run BFS from A: a `vis` array marks visited cells, and a `pare` array stores, for each cell,
   *which of the 4 directions* was used to first reach it (i.e. the index into `dr`/`dc`/`mv`).
3. Stop early once B is popped from the queue (optional optimization — BFS would find it anyway,
   but this avoids exploring the rest of the grid unnecessarily).
4. If B was never marked visited, no path exists → print `NO`.
5. Otherwise, reconstruct the path by walking backward from B: at each cell, `pare` tells you which
   direction was used to arrive there, so moving in the opposite direction steps back toward A.
   Collect these direction characters, then reverse the collected string to get it in
   start-to-end order.
6. Print `YES`, the path length, then the path string.

## Complexity

- **Time:** O(n·m) — BFS visits each cell at most once, and each visit does O(1) work (checking 4
  neighbors). Path reconstruction afterward is O(path length), which is at most O(n·m).
- **Space:** O(n·m) — for the grid, `vis`, `pare`, and the BFS queue in the worst case.

## Code

See [`solution.cpp`](./solution.cpp).

## Edge cases considered

- A and B adjacent or identical-looking start/end areas.
- No path exists (surrounded by walls) — handled by checking `vis[dx][dy]` after BFS completes.
- Large grid (n, m up to 1000) — BFS with a queue avoids the recursion-depth risk that a DFS-based
  approach would have on a grid this size.

## Notes / gotchas

- Must use BFS, not DFS — DFS finds *a* path but offers no shortest-path guarantee.
- `pare[x][y]` stores a *direction index*, not a parent coordinate — reconstructing the path means
  subtracting `dr[i]`/`dc[i]` (i.e. walking backward along the same direction) rather than storing
  and re-deriving parent coordinates directly. Either works; this is just the more compact version.
- The direction char array `mv` must stay in the same order as `dr`/`dc` — if you reorder one
  without the other, the printed path will still have the right length but describe the wrong moves.
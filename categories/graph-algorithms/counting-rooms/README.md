# Counting Rooms

**CSES link:** https://cses.fi/problemset/task/1192
**Category:** graph-algorithms
**Tags:** dfs, flood-fill, connected-components, grid

## Problem summary

Given an n×m grid of floor (`.`) and wall (`#`) squares, count the number of "rooms" — maximal
groups of floor squares connected to each other via up/down/left/right moves.

## Intuition

This is the classic connected-components-on-a-grid problem. Each room is exactly one connected
component of floor cells under 4-directional adjacency. So: scan every cell, and whenever an
unvisited floor cell is found, it must be the start of a room nobody has counted yet — flood-fill
(DFS/BFS) outward from it to mark the whole room visited, then bump the room counter. Cells already
visited get skipped, since they belong to a room already counted.

## Approach

1. Read the grid into a vector of strings.
2. Keep a `vis` 2D array marking visited floor cells.
3. Iterate over every cell `(i, j)`. If it's floor and unvisited, it's a new room: increment the
   count and DFS from there, marking every reachable floor cell as visited.
4. DFS checks bounds, visited status, and that the cell is floor (`.`) before recursing into a
   neighbor.
5. Print the final room count.

## Complexity

- **Time:** O(n·m) — every cell is visited and marked exactly once across all DFS calls combined;
  the double loop that finds unvisited starting cells is also O(n·m).
- **Space:** O(n·m) — for the grid itself and the `vis` array. The DFS call stack can also grow up
  to O(n·m) in the worst case (e.g. one long snaking room), see note below.

## Code

See [`solution.cpp`](./solution.cpp).

## Edge cases considered

- All walls (0 rooms) — the double loop just never triggers a DFS.
- All floor (1 room) — a single DFS call visits everything.
- 1×1 grid.

## Notes / gotchas

- With n, m up to 1000, a grid can have up to 10^6 cells. A single room shaped like a long spiral
  or snake could push the recursive DFS call stack to depth ~10^6, which is a real stack-overflow
  risk on some judges/compilers depending on stack size. It passes on CSES as written, but if it
  ever TLEs/crashes elsewhere, switching to an explicit stack (iterative DFS) or BFS with a queue
  removes that risk entirely.
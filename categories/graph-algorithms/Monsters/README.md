# Monsters

**CSES link:** https://cses.fi/problemset/task/1194
**Category:** graph-algorithms
**Tags:** bfs, multi-source-bfs, grid, shortest-path, path-reconstruction

## Problem summary

On a grid with walls, floor, a player start (`A`), and multiple monsters (`M`), find a path from the
player to any boundary cell such that at every point along the path, the player reaches each cell
strictly before any monster could reach that same cell (monsters move optimally and know the plan in
advance). Print `YES`/`NO`, and if `YES`, the path as a direction string.

## Intuition

The key reframe: "safe from monsters that might know your path" doesn't mean simulating monster
behavior — it means the player can only ever safely step onto a cell if the player's distance to
that cell (in steps) is strictly less than the *closest* monster's distance to that same cell. If a
monster could reach a cell in the same number of steps or fewer, that cell is compromised no matter
what path the player takes, since the monster can always choose to head straight there.

This turns into a two-BFS problem:
1. **Multi-source BFS from all monsters simultaneously** gives, for every cell, the minimum number
   of steps for *any* monster to reach it (`monstertime`). Multi-source BFS works by seeding the
   queue with all monster positions at distance 0 up front — the BFS then naturally computes the
   distance from the *nearest* monster to every cell, exploring in true multi-source order.
2. **BFS from the player**, but only allowed to step into a cell if the player's arrival time there
   is strictly less than that cell's `monstertime` — cells that fail this check are simply never
   enqueued, so they're never used in any path.
3. The first time this player BFS pops a boundary cell, that's the nearest safe escape (BFS
   guarantees shortest path in an unweighted grid), and the walk is complete.

## Approach

1. Parse the grid; collect all monster positions and the single player start position.
2. Run BFS from all monster cells at once (`monstertime` initialized to 0 for every monster
   simultaneously, `INF` elsewhere) to get each cell's monster-arrival-time.
3. Run BFS from the player's start cell. When considering a neighbor, only enqueue it if:
   - it's in-bounds, not a wall, and not yet visited, **and**
   - `dista[current] + 1 < monstertime[neighbor]` (player gets there strictly first).
   Track `parent` and the direction used to reach each cell for path reconstruction.
4. If a boundary cell (`r==0 || c==0 || r==n-1 || c==m-1`) is ever popped from the player's BFS
   queue, that's the escape point — stop immediately.
5. If the queue empties with no boundary cell reached, print `NO`.
6. Otherwise reconstruct the path backward from the escape cell via `parent`/`movedir`, reverse it,
   and print `YES`, the path length, then the path.

## Complexity

- **Time:** O(n·m) — two separate BFS passes over the grid, each visiting every cell at most once
  with O(1) work per cell (checking 4 neighbors).
- **Space:** O(n·m) — for the grid, `monstertime`, `dista`, `parent`, and `movedir` arrays, plus the
  BFS queues.

## Code

See [`solution.cpp`](./solution.cpp).

## Edge cases considered

- Player already on a boundary cell (e.g. test 11, test 16, test 25) — the BFS immediately pops the
  start cell, sees it's already a boundary, and returns a path of length 0.
- No monsters at all — `monstertime` stays `INF` everywhere, so every reachable cell is safe and the
  answer reduces to "can the player reach any boundary cell" (a plain BFS reachability check).
- Player fully boxed in by monsters/walls with no safe boundary route — correctly returns `NO`
  (e.g. test 13, where monsters surround the player on all sides).
- Large grids (1000×1000) — both BFS passes stay linear, well within the 1-second limit as shown by
  the fast times on the largest test cases.

## Notes / gotchas

- **Strict inequality matters**: `dista[r][c] + 1 < monstertime[nx][ny]`, not `<=`. If the player
  and a monster would arrive at a cell at the *same* time, that's not safe — the monster could be
  standing there simultaneously (or waiting) to catch the player, so ties must be excluded from safe
  cells, not treated as safe.
- **Multi-source BFS from monsters must run in a single combined BFS**, not one BFS per monster —
  seeding all monster positions into the queue before starting guarantees `monstertime[cell]`
  reflects the *nearest* monster's distance, computed in one linear pass rather than repeating BFS
  once per monster (which would be far more expensive with many monsters).
- Structured bindings (`auto [r, c] = q.front();`) need C++17 — the compiler report shows a warning
  under C++11 but it still compiles and runs correctly, since GCC extensions typically support this
  syntax even when the strict standard flag doesn't request it.
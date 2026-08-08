# Shortest Routes II

**CSES link:** https://cses.fi/problemset/task/1672
**Category:** graph-algorithms
**Tags:** floyd-warshall, all-pairs-shortest-path, dynamic-programming

## Problem summary

Given n cities (n ≤ 500), m weighted two-way roads, and q queries (q up to 1e5), answer each query
with the shortest route length between two given cities, or -1 if no route exists.

## Intuition

The key differentiator from Shortest Routes I is the huge number of queries between *arbitrary*
pairs of cities — not just from a single fixed source. Running Dijkstra separately for every unique
query source would be wasteful and, worse, redundant across the ~1e5 queries. Since n is small
(≤500), it's far more efficient to precompute the shortest distance between **every** pair of cities
once, then answer each query in O(1) by table lookup.

**Floyd-Warshall** is exactly this: an O(n³) dynamic program that computes all-pairs shortest paths.
Its core idea is incremental — `dist[i][j]` is refined by considering each city `k` in turn as a
possible "waypoint": is going `i -> k -> j` shorter than the current best `i -> j`? Trying every k as
an intermediate, in order, guarantees the final `dist[i][j]` is the true shortest path once all n
cities have been considered as potential waypoints.

## Approach

1. Read n, m, q. Initialize an (n+1)×(n+1) distance matrix to `INF`, with `dist[i][i] = 0` for
   every city (staying put costs nothing).
2. For each of the m roads, set `dist[a][b]` and `dist[b][a]` to the minimum of their current value
   and the new edge weight (roads are two-way; multiple roads between the same pair can exist, so
   take the minimum, not just overwrite).
3. Run the Floyd-Warshall triple loop: for each waypoint `k`, for each pair `(i, j)`, relax
   `dist[i][j]` via `dist[i][k] + dist[k][j]` if that's shorter — but only when both legs are
   actually reachable (`!= INF`), to avoid nonsensical "shorter" paths built from unreachable pieces.
4. For each query `(a, b)`, look up `dist[a][b]` directly: print it if finite, else print -1.

## Complexity

- **Time:** O(n³ + q) — the Floyd-Warshall triple loop dominates at O(n³) (n ≤ 500 → up to 1.25×10⁸
  operations, which fits the 1-second limit); each of the q queries is then an O(1) lookup.
- **Space:** O(n²) — the full distance matrix, which is the whole point: trading O(n²) memory for
  O(1)-per-query answers instead of re-running a shortest-path search per query.

## Code

See [`solution.cpp`](./solution.cpp).

## Edge cases considered

- No route between two cities at all (disconnected graph) — `dist[a][b]` stays `INF`, correctly
  printed as -1 (test 5, test 10 both exercise this).
- Multiple edges between the same city pair with different weights — handled by taking the min when
  reading input, before Floyd-Warshall even runs (test 15 has many parallel edges between the same
  pair).
- Querying a city against itself (`a == b`) — `dist[i][i]` initialized to 0 up front, so this is
  correct without any special-casing in the query loop (test 16).
- Dense graphs where m approaches n² (test 11, test 12 have m in the tens of thousands for n=500) —
  doesn't change the algorithm's complexity, since Floyd-Warshall's O(n³) cost is independent of m.

## Notes / gotchas

- **The `!= INF` guard before relaxing is important** — without it, `dist[i][k] + dist[k][j]` could
  silently overflow or produce a meaningless "distance" when either leg is actually unreachable
  (`INF + INF` or `INF + real_number`), potentially corrupting `dist[i][j]` with a bogus finite value
  even though no real path exists. Checking both legs are finite before comparing avoids this.
- `INF = 5e11` is chosen well above any real possible distance (max edge weight 1e9 × up to n-1=499
  edges in a path ≈ 5×10¹¹), while staying safely inside `long long` range so that `INF + INF`
  wouldn't overflow even if the guard above were accidentally omitted — a bit of defense in depth.
- Floyd-Warshall only makes sense here because **n is small** (≤500, so n³ ≈ 1.25×10⁸). This
  approach would not scale to Shortest Routes I's constraints (n up to 1e5) — that's precisely why
  that problem uses single-source Dijkstra instead of an all-pairs method.
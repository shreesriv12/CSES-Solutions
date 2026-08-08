# Building Roads

**CSES link:** https://cses.fi/problemset/task/1666
**Category:** graph-algorithms
**Tags:** union-find, disjoint-set-union, connected-components

## Problem summary

Given n cities and m existing roads, find the minimum number of new roads needed so every city is
reachable from every other city, and output one valid road for each connection to add.

## Intuition

"Minimum roads to connect everything" is really just "how many separate connected components exist,
and pick one representative from each so they can all be chained together." If there are k
components, only k−1 new roads are needed — connect representative 1 to representative 2, 2 to 3,
and so on (a chain), which merges all components into one with the fewest possible new edges.

Union-Find (DSU) is the natural fit here: process all m existing roads as union operations, then
whatever distinct "roots" remain are exactly the connected components.

## Approach

1. Build a DSU over n nodes (1-indexed, size n+1 to avoid off-by-one).
2. For each of the m existing roads, union the two endpoints.
3. After processing all roads, scan every city 1..n: any city that is its own root
   (`findUPar(i) == i`) is the representative of a distinct component. Collect these into a set.
4. If there are k such representatives, print k−1 (the number of roads to add).
5. Print k−1 lines chaining consecutive representatives together: `res[0]-res[1]`,
   `res[1]-res[2]`, ..., which is a valid (not necessarily unique) way to connect all components.

## Complexity

- **Time:** O((n + m) · α(n)) — each `findUPar`/union call is near-O(1) amortized (α is the inverse
  Ackermann function, effectively constant) thanks to path compression and union by size. m unions
  plus an O(n) scan to find representatives.
- **Space:** O(n) — for the `parent` and `size` arrays plus the set of representatives.

## Code

See [`solution.cpp`](./solution.cpp).

## Edge cases considered

- Already fully connected (single component) — output is `0` with no road lines, since
  `roads.size() - 1 == 0` and the loop over `res` doesn't execute.
- No existing roads at all (m can be as low as... check constraints, but conceptually if every city
  starts isolated) — every city is its own component, so n−1 roads get printed.
- n = 1 — a single city needs 0 roads; `roads.size()` is 1, so the answer is 0.

## Notes / gotchas

- `unordered_set<int>` doesn't guarantee any particular iteration order, so the specific roads
  printed can differ between runs/machines even for the same input — that's fine, since CSES accepts
  *any* valid solution, not a specific one. This is visible in the submission: the judge's expected
  output chains representatives in numeric order (`1 2`, `2 3`, ...) while this solution's output
  chains them in whatever order the hash set iterates (e.g. `7 5`, `5 4`, ...) — both are accepted
  because the problem only requires *a* valid road set, not a specific one.
- The compiler warning (`comparison of integer expressions of different signedness`) on
  `i < res.size()` is harmless here since `i` stays small and non-negative, but casting to
  `(int)res.size()` (as done above) or using `size_t i` silences it cleanly.
# Flight Discount

**CSES link:** https://cses.fi/problemset/task/1195
**Category:** graph-algorithms
**Tags:** dijkstra, shortest-path, forward-backward-dijkstra, reverse-graph

## Problem summary

Given n cities and m one-way weighted flights, find the cheapest route from city 1 to city n where
exactly one flight along the route can have its price halved (rounded down), using a discount
coupon that can be used at most once.

## Intuition

The natural instinct is to model "used the coupon or not" as extra state — e.g. Dijkstra over a
doubled state space `(node, coupon_used)`. That works, but there's a cleaner reformulation: **the
discounted edge is used exactly once, somewhere along the path**, splitting the path into "before the
discount" and "after the discount." So instead of tracking state during a single search, precompute
two independent things:

1. `dist1[u]` = cheapest cost from city 1 to u (normal Dijkstra, forward).
2. `dist2[v]` = cheapest cost from v to city n (Dijkstra on the **reversed** graph, since Dijkstra
   only computes shortest paths *from* a source, not *to* a target — reversing all edges turns "cost
   to reach n" into "cost from n in the reversed graph," which is directly computable).

Then, for every edge `(u, v, w)` in the original graph, consider using *that specific edge* as the
discounted one: total cost = `dist1[u] + w/2 + dist2[v]`. Trying every edge as the discount
candidate and taking the minimum over all of them gives the true answer, since the optimal route's
discounted edge must be *some* edge in the graph — checking all of them covers every possibility.

## Approach

1. Read n, m and the m flights, building both a forward adjacency list (`adj`) and a reverse
   adjacency list (`revadj`, edges flipped), plus a flat list of all edges for the final scan.
2. Run Dijkstra from city 1 on the forward graph → `dist1[]`, cheapest cost from 1 to every city.
3. Run Dijkstra from city n on the reverse graph → `dist2[]`, which equals cheapest cost from every
   city to n in the *original* graph (since traversing reversed edges from n corresponds exactly to
   traversing original edges *toward* n).
4. For every original edge `(u, v, w)`, compute the candidate total: `dist1[u] + w/2 + dist2[v]`
   (integer division handles the floor rounding the problem specifies).
5. The answer is the minimum such candidate across all m edges — this represents the best route that
   uses exactly that edge as its one discounted flight.

## Complexity

- **Time:** O((n + m) log n) — two Dijkstra runs, each with the standard complexity, plus a final
  O(m) scan over all edges to find the best discount candidate.
- **Space:** O(n + m) — forward adjacency list, reverse adjacency list, the flat edge list, and two
  distance arrays.

## Code

See [`solution.cpp`](./solution.cpp).

## Edge cases considered

- The optimal route doesn't actually need the discount to be beneficial in some cheap-edge sense —
  doesn't matter, since every edge is tried as the discount candidate uniformly, including edges
  where halving barely helps; the minimum naturally picks whichever is genuinely best.
- Single direct edge from 1 to n (test 19) — `dist1[1] + w/2 + dist2[n]` reduces to just `0 + w/2 +
  0`, correctly the discounted single-flight price.
- Very large weights (up to 1e9) across long chains — using `long long` throughout avoids overflow
  when summing `dist1[u] + w/2 + dist2[v]` for large graphs (test 20's answer is ~1e14).

## Notes / gotchas

- **The reverse-Dijkstra trick is the crux of this solution** — plain Dijkstra computes shortest
  paths *from* a fixed source outward; there's no direct way to ask "shortest path *to* a fixed
  target" without either reversing the graph or, in an undirected graph, exploiting symmetry (which
  doesn't apply here since flights are one-way). Reversing every edge and running Dijkstra from n
  turns the "cost to reach n" question into an equivalent "cost from n" question on the flipped
  graph.
- `dist1[0]` and `dist2[0]` are explicitly set to 0, though city 0 doesn't exist in a 1-indexed
  problem — this is defensive/vestigial (likely harmless leftover) since node 0 is never referenced
  by any real edge or in the final scan over `edges`, so it has no effect on correctness here.
- Trying *every* edge as the discount candidate, rather than trying to cleverly guess which one, is
  what makes this approach correct: there's no way to know in advance which edge benefits most from
  discounting without this exhaustive-but-still-linear final pass.
# Cycle Finding

**CSES link:** https://cses.fi/problemset/task/1197
**Category:** graph-algorithms
**Tags:** bellman-ford, negative-cycle-detection, cycle-reconstruction

## Problem summary

Given a directed graph with n nodes, m edges, and possibly negative edge weights, determine whether
it contains a negative cycle. If so, print `YES` followed by the nodes of one such cycle in order;
otherwise print `NO`.

## Intuition

Bellman-Ford's classic extra guarantee beyond plain shortest-path computation: after n−1 relaxation
passes, distances are correct *if there's no negative cycle*. Running one **additional** (nth) pass
and checking whether any edge can still be relaxed detects exactly that — a negative cycle exists
somewhere reachable in the graph.

The trickier part is **reconstructing** an actual cycle, not just detecting one exists. The key
insight: if node `x` was still relaxed on the nth pass, then `x` is either on a negative cycle, or
downstream of one. Walking backward through `parent[]` n times from `x` is guaranteed to land
*inside* the actual cycle (not just near it) — because a path of length n backward through parent
pointers must revisit a node if the graph has ≤ n nodes total, and doing so specifically lands on a
node that's part of the negative cycle itself, not just approaching it. From that confirmed
in-cycle node, following `parent[]` around once more traces out the full cycle until returning to
the start.

## Approach

1. Read n, m and the m directed weighted edges into an adjacency list. Initialize `dist[]` to 0 for
   every node (not `INF`) — this cleverly means Bellman-Ford effectively runs from *all* nodes
   simultaneously, so any negative cycle anywhere in the graph gets detected, not just ones reachable
   from a single fixed source.
2. Run n rounds (not n−1) of full relaxation over all edges. Track `parent[]` for path
   reconstruction. On the nth round, if any edge is still successfully relaxed, that's a definitive
   negative-cycle signal — record which node (`x`) was last updated.
3. If no relaxation happened on the extra round, no negative cycle exists → print `NO`.
4. Otherwise, walk backward n times via `parent[x] -> x` to guarantee landing on a node truly inside
   the cycle (not just downstream of it).
5. From that confirmed in-cycle node, follow `parent[]` repeatedly, collecting nodes, until arriving
   back at the same node — that closes the loop. Reverse the collected list (since it was built
   backward) and append the start node again to explicitly show the cycle closing.
6. Print `YES` followed by the cycle.

## Complexity

- **Time:** O(n·m) — n full relaxation rounds, each O(m), matching standard Bellman-Ford complexity.
- **Space:** O(n + m) — adjacency list, `dist[]`, `parent[]`, and the reconstructed cycle list.

## Code

See [`solution.cpp`](./solution.cpp).

## Edge cases considered

- No negative cycle exists anywhere (test 3, 11, 13, 15, 19, 20, 21, 22, 27) — correctly prints `NO`.
- Self-loop with negative weight (test 26: `1 1 -1`) — a single-node cycle, correctly detected and
  printed as `1 1`.
- Multiple negative cycles in the graph — any one is accepted; which one gets found depends on
  traversal/relaxation order, not a specific "canonical" cycle (see note below).
- Zero-weight cycles (test 20: weights all 0) — correctly identified as *not* negative (a cycle
  summing to exactly 0 doesn't qualify), printing `NO`.

## Notes / gotchas

- **Any valid negative cycle is accepted, not a specific one.** Comparing this solution's printed
  cycle against CSES's displayed "correct output" is misleading when they differ — e.g. test 1 shows
  `13 4 2 18 5 13` expected vs. `18 5 13 9 18` produced, yet both pass, because the judge only checks
  that the printed sequence is *a* genuine negative cycle in the graph, not that it matches a
  reference. Which specific negative cycle gets found depends on edge relaxation order, which in
  turn depends on adjacency-list insertion order.
- **`dist[]` initialized to 0 everywhere, not `INF`**, is a deliberate and important choice — since
  we're not asking "is there a negative cycle reachable from node 1," but "does a negative cycle
  exist anywhere," starting every node's distance at 0 effectively treats every node as its own
  virtual source, so relaxations propagate outward from all of them at once and any negative cycle
  anywhere in the graph gets caught.
- Walking back **exactly n times** before starting cycle reconstruction is what guarantees landing
  strictly inside the cycle rather than merely on a node the cycle eventually flows into — with only
  n nodes total, n backward hops through parent pointers are enough to force a repeat, and that
  repeat is guaranteed to occur within the cycle itself.
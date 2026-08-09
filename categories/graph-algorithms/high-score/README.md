# High Score

**CSES link:** https://cses.fi/problemset/task/1673
**Category:** graph-algorithms
**Tags:** bellman-ford, longest-path, negative-cycle-detection, reverse-graph

## Problem summary

Given n rooms and m one-way tunnels, each changing your score by some x (positive or negative),
find the maximum score achievable walking from room 1 to room n. Tunnels can be reused. If the score
can be made arbitrarily large, print -1.

## Intuition

This is a **longest path** problem, not shortest — but with both positive and negative weights,
which rules out Dijkstra entirely (Dijkstra assumes non-negative weights). The standard trick:
negate every edge weight, turning "maximize score" into "minimize negated score," i.e. a normal
shortest-path problem — solvable with **Bellman-Ford**, which tolerates negative edges (unlike
Dijkstra) and can additionally *detect* negative cycles.

Why negative cycles matter: if there's a cycle with negative total weight (which becomes a
*positive*-weight cycle after negation, meaning the *original* score can be incremented forever)
that's reachable from room 1 **and** can still reach room n, the score is unbounded — infinite loops
through that cycle keep improving it — so the answer is -1. A negative cycle elsewhere in the graph
(unreachable from 1, or unable to reach n) doesn't affect the actual room-1-to-room-n answer at all
and must not trigger a false "-1".

## Approach

1. Read n, m and the tunnels, storing each edge with its weight **negated** (turning
   maximize-score into minimize-distance). Also build a reverse adjacency list for later.
2. Run Bellman-Ford for n−1 iterations from room 1: relax every edge repeatedly; after n−1 passes,
   `dist[]` holds correct shortest (negated) distances *if no negative cycle affects them*.
3. Run one more relaxation pass: any edge that can *still* be relaxed after n−1 iterations indicates
   its destination node sits on or downstream of a negative cycle — mark that destination `bad`.
4. To determine whether a `bad` node actually corrupts the room-1→room-n answer, check whether it's
   also able to *reach* room n: build a reverse graph and BFS backward from n, marking every node
   that can reach n as `canreach`.
5. If any node is both `bad` (affected by a negative cycle) and `canreach` (able to reach the
   destination), the score is genuinely unbounded on some room-1-to-n path → print -1.
6. Otherwise, the computed `dist[n]` is valid — negate it back to get the true maximum score.

## Complexity

- **Time:** O(n·m) — Bellman-Ford's n−1 relaxation passes, each O(m), dominate; the extra pass for
  negative-cycle detection is O(m), and the reverse BFS is O(n + m). Overall O(n·m).
- **Space:** O(n + m) — edge list, `dist[]`, `bad[]`, `canreach[]`, reverse adjacency list, and the
  BFS queue.

## Code

See [`solution.cpp`](./solution.cpp).

## Edge cases considered

- A negative cycle exists in the graph, but it's not reachable from room 1 or can't reach room n —
  correctly ignored, since `bad[i] && canreach[i]` only fires for cycles that actually matter to the
  room-1-to-n path (tests 5, 9, 13, 26, 38, 41 all have cycles/repeated edges but finite valid
  answers).
- A genuinely relevant negative cycle (reachable from 1, can reach n) — correctly detected as -1
  (many test cases, e.g. test 6, 7, 18, 22, 24 among others).
- n = 1 (single room, start equals end) — a self-loop tunnel is the only possible edge; if its
  negated weight is positive (i.e. original weight negative) it doesn't form a usable negative cycle
  in the negated graph the way this problem defines "reachable and can reach n" (both are trivially
  true for the same single node), so behavior depends on the specific self-loop weight (tests 37, 40,
  43 explore exactly this).

## Notes / gotchas

- **Negating weights up front** is the crucial reframing: it turns an otherwise-unfamiliar "maximum
  score with negative edges" problem into textbook Bellman-Ford shortest-path-with-negative-cycle-
  detection, which is a well-known, well-tested pattern. Forgetting to negate the final answer back
  (`-dist[n]`, not `dist[n]`) is an easy mistake once this trick is applied.
- **Negative cycle detection alone is not sufficient** — a naive solution might print -1 the moment
  *any* negative cycle is found anywhere in the graph, but that's wrong whenever the cycle is
  irrelevant to the room-1-to-n path. The `bad ∩ canreach` check (via the reverse-graph BFS) is what
  correctly restricts "-1" to only genuinely-unbounded cases.
- Structured bindings (`auto &[u, v, w] : adj`) require C++17; compiles under GCC's C++11 mode with
  a warning but no error, same situation as in the Monsters solution.
# Flight Routes

**CSES link:** https://cses.fi/problemset/task/1196
**Category:** graph-algorithms
**Tags:** dijkstra, k-shortest-paths, priority-queue

## Problem summary

Given n cities, m one-way weighted flights, and a value k (up to 10), find the prices of the k
cheapest routes from city 1 to city n. A route may revisit cities, and multiple routes with equal
price are all counted separately (not deduplicated).

## Intuition

This is a variant of Dijkstra called **k-shortest-paths**, and the modification is surprisingly
small: standard Dijkstra visits each node exactly once, since after the first (cheapest) time a node
is popped, any later pop of the same node is guaranteed to be a worse or equal path — so it's
skipped. For k-shortest-paths, the idea is: instead of allowing a node to be finalized only once,
allow it to be popped/processed **up to k times**. The k-th time a node is popped from the priority
queue represents the k-th cheapest distinct route reaching that node.

Because the priority queue always pops the globally cheapest remaining route so far, the first k
times the *destination* node n gets popped are exactly the k cheapest route prices, in sorted order
— no separate sorting step needed at the end.

## Approach

1. Read n, m, k and the m directed weighted flights into an adjacency list.
2. `cnt[u]` tracks how many times node u has been "settled" (processed) so far, capped by k.
3. Push `(distance=0, node=1)` onto a min-priority-queue. Standard Dijkstra loop:
   - Pop the cheapest `(d, u)`. If `cnt[u]` has already reached k, this route is redundant — skip it
     (this node has already contributed its k cheapest arrivals; anything more is unnecessary).
   - If `u == n`, this is one of the k cheapest routes to the destination — record its price. Stop
     once k such routes have been collected.
   - Otherwise, increment `cnt[u]` and push every outgoing edge's resulting distance/node onto the
     queue, to be considered for further extension.
4. Print the k collected prices, which come out already sorted (ascending) by construction, since
   the priority queue always yields the next-cheapest overall route first.

## Complexity

- **Time:** O(k · m · log(k · n)) — in the worst case, each node can be pushed onto the queue up to
  k times (bounded by `cnt[u] < k`), and each push/pop is O(log(queue size)), where the queue size is
  bounded by O(k·m) pushes total across the whole run.
- **Space:** O(n + m) for the adjacency list and `cnt[]` array, plus O(k·m) for the priority queue in
  the worst case.

## Code

See [`solution.cpp`](./solution.cpp).

## Edge cases considered

- Multiple routes with identical total price (explicitly required by the problem, e.g. the sample:
  two routes both priced 4) — since routes aren't deduplicated by node/path, only by the `cnt[u] < k`
  cap per node, equal-price distinct routes are both counted separately, matching the expected
  output.
- Graphs allowing cycles/revisits ("a route can visit the same city several times") — since nodes
  are allowed to be processed up to k times rather than just once, revisiting is naturally supported;
  a node isn't permanently "closed off" after its first visit the way plain Dijkstra would.
- Small k relative to available routes vs. large k (up to 10) — the same mechanism handles both,
  since `cnt[u] < k` scales the allowed revisits directly with k.
- Multiple parallel edges between the same pair of cities with different weights (test 17: three
  edges from 1 to 2 with weights 1, 1, 2) — each edge is pushed independently, so parallel edges
  naturally contribute separate candidate routes.

## Notes / gotchas

- **The `cnt[u] >= k` check must happen on pop, not on push** — pushing is cheap and doesn't need
  gating (over-pushing just means some entries get discarded later), but processing (expanding a
  node's neighbors) must be capped, or the algorithm could do unbounded work revisiting a node far
  more than k times, especially in graphs with cycles.
- This works because Dijkstra's priority queue always yields **globally non-decreasing** distances,
  so limiting each node to its first k *pops* (not first k edges considered) correctly captures its
  k cheapest distinct arrival distances — later pops of the same node are guaranteed to be equal or
  more expensive routes.
- Without cycles, a plain "k shortest simple paths" algorithm might be needed instead — but since
  this problem explicitly permits revisiting cities, the simpler node-repeat-count approach is
  sufficient and avoids the complexity of tracking full paths.
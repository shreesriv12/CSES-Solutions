# Round Trip

**CSES link:** https://cses.fi/problemset/task/1669
**Category:** graph-algorithms
**Tags:** dfs, cycle-detection, undirected-graph, backtracking

## Problem summary

Given n cities and m roads (undirected graph), find any cycle: a route starting and ending at the
same city, passing through 2 or more distinct intermediate cities, with no repeated intermediate
city. Print the cycle if one exists, or `IMPOSSIBLE` if the graph has no cycle at all.

## Intuition

A cycle in an undirected graph is found by DFS the moment you hit a **visited-but-not-finished**
node that *isn't* the immediate parent you just came from. In an undirected adjacency list, every
edge appears twice (once from each endpoint), so the edge you just walked *in* will always show the
parent as a neighbor — that has to be explicitly excluded, otherwise every single edge looks like a
trivial 2-node "cycle" that isn't real.

Three visited-states matter: 0 = never visited, 1 = currently on the DFS stack (an ancestor in the
current path), 2 = fully finished (explored, popped off the stack). Finding a neighbor in state 1 —
not the parent — means the current path has looped back onto itself, i.e. found a genuine cycle,
and the ancestor chain between that point and now (tracked via the `parent` array) is exactly the
cycle.

## Approach

1. Build the adjacency list from the m roads (undirected: both directions).
2. Run DFS from every unvisited node (handles disconnected graphs — a cycle could exist in any
   component).
3. In DFS(u, p): mark u as "on stack" (state 1), record its parent p. For each neighbor v:
   - Skip v if it's exactly the parent (the edge just traversed to get here).
   - If v is unvisited, recurse into it.
   - If v is already "on stack" (state 1), a cycle is found: walk backward via `parent` from u up
     to v, collecting nodes, then append v again to close the loop and reverse to get a sensible
     order.
4. After all neighbors of u are processed with no cycle found, mark u "finished" (state 2).
5. Stop the outer loop as soon as any component yields a cycle. If none is found after checking all
   components, print `IMPOSSIBLE`.

## Complexity

- **Time:** O(n + m) — each node is visited once, each edge examined from both endpoints, and cycle
  reconstruction (when found) walks at most n ancestors — so the whole process stays linear in the
  graph size.
- **Space:** O(n + m) — adjacency list, plus O(n) each for `visited`, `parent`, and the recursion
  stack in the worst case (a long path before finding a cycle).

## Code

See [`solution.cpp`](./solution.cpp).

## Edge cases considered

- Tree / forest (no cycle exists anywhere) — every node ends up fully finished (state 2) without
  ever hitting a state-1 neighbor other than the parent, so `IMPOSSIBLE` is printed correctly.
- Multiple disconnected components, cycle only in one of them — outer loop tries every unvisited
  node as a fresh DFS root, so a cycle buried in a later component still gets found.
- Self-contained small cycles (triangle: 3 nodes, 3 edges) — smallest valid cycle, correctly
  detected and reconstructed.
- n up to 1e5 with a long path before any cycle — recursion depth can approach n; accepted here, but
  see note below.

## Notes / gotchas

- **Any valid cycle is accepted, not the "canonical" one.** Comparing this submission's output
  against CSES's shown "correct output" line by line is misleading — they frequently differ (e.g.
  test 15 expects `1 3 2 1` while this solution printed `1 2 3 1`, test 18 differs entirely in
  direction) yet both are ACCEPTED, since CSES only checks that the printed sequence is *a* valid
  cycle in the graph, not that it matches a specific reference cycle. DFS traversal order (which
  depends on the order neighbors were pushed into the adjacency list) determines which cycle gets
  found first when a graph contains several.
- Global mutable state (`adj`, `visited`, `parent`, `cycle`, `found`) instead of passing everything
  through function parameters — fine for a single-shot competitive programming submission, but would
  need cleanup/reset logic if this DFS were ever called multiple times in the same run (e.g. inside
  a multi-test-case loop).
- Recursive DFS on a graph with up to 1e5 nodes risks stack overflow in the worst case (e.g. one
  long chain before finally closing a cycle) — passed here within CSES's stack limits, but an
  iterative DFS with an explicit stack would remove that risk if ever ported to a stricter judge.
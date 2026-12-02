# NP1913 — 樹上的數 (Numbers on a Tree)

Source: CSP-J/S & NOIP (Local Competitions), via the HKOI Online Judge (https://judge.hkoi.org/task/NP1913). Time limit 1.000 s, memory limit 256 MB. (The problem statement is © China Computer Federation.)

## Problem

A tree has `n` nodes; the numbers `1..n` start one per node (the input gives, for each number, the node where it starts). Delete the `n − 1` edges one at a time in an order of your choosing; when an edge is deleted, the numbers at its two endpoints swap, then the edge disappears. After all deletions, let `P_i` be the final node of number `i`. Find the lexicographically smallest achievable `P`. There are `T ≤ 10` test cases, `n ≤ 2×10³`. Input is read from `tree.in`, output written to `tree.out`.

### Sample

Input (4 test cases):

```
4
5
2 1 3 5 4
1 3
1 4
2 4
4 5
5
3 4 2 1 5
1 2
2 3
3 4
4 5
5
1 2 5 3 4
1 2
1 3
1 4
1 5
10
1 2 3 4 5 7 8 9 10 6
1 2
1 3
1 4
1 5
5 6
6 7
7 8
8 9
9 10
```

Output:

```
1 3 4 2 5
1 3 5 2 4
2 3 1 4 5
2 3 4 5 6 1 7 8 9 10
```

(The judge page's text extraction truncates the fourth case's input cell at 50 tokens; the rendered page shows the full 72 tokens reproduced above, and only the full version reproduces the printed output. A second sample is offered on the judge only as downloadable files `tree/tree2.in`, `tree/tree2.ans`.)

## Answer

`solution.cpp` (C++17, file I/O via `freopen` on `tree.in` / `tree.out`). Each number travels along the unique tree path from its start node to its final node, crossing the path's edges in order; every edge is crossed by exactly one number in each direction (direction slots are exclusive), and deletion times increase along every number's path. At any node, the incident edges are deleted in a total order and numbers flow through the node from each edge to the next in that order, so the in/out edge pairs of already-fixed numbers form disjoint chains ("blocks") on each node's incident edges.

Fix the numbers in increasing order. The state is the partial order on edges forced so far — path chains, plus endpoint fans: a fixed number's first edge precedes every other edge at its start node, and its last edge follows every other edge at its destination — maintained as bitset transitive closure, together with the block partition of every node's incident edges. A candidate path for the next number is feasible iff no edge is crossed in the travelling direction by an earlier number; adding its chain creates no cycle in the forced order; the block of its first edge can be first at the start node (no outside incident edge reaches any of its members); at every intermediate node the blocks of the in-edge and out-edge can be merged (neither reaches the other's members, and no third incident edge is forced between them in either direction); the block of its last edge can be last at the destination (none of its members reaches an outside incident edge); and the destination is not an earlier number's destination. A DFS from the start node with these checks (plus a subtree-minimum prune that only skips branches unable to improve the best destination found) reaches exactly the feasible destinations; the smallest is chosen, its slots claimed, its blocks merged, and its chain and endpoint fans added to the order.

Two subtleties drive the design. First, the endpoint fans are genuine forced constraints, not conveniences: in sample case 2 (a chain, number 2 fixed from node 4 to node 3), number 3 must *not* be allowed to end at node 4 even though its path there is locally consistent, because number 2's start forces edge (3,4) before edge (4,5) at node 4, so (3,4) cannot be last at node 4 — without the fan, the greedy strands number 5. Second, pairwise "shares at most one edge" rules are insufficient: on a star, a multi-number cycle through the centre (sample case 3) is only visible in the transitive closure and the block structure, not in any pairwise check.

## Verification

The sample reproduces (all 4 cases). Checked against exhaustive enumeration of all deletion orders on 200 random trees with `n ≤ 8` across two seeds — 0 mismatches. Maximum-size inputs (`n = 2000`: random tree, chain, star) each run in about 0.9 s on the archive machine.

# M1853 Node Removal

Source: [HKOI Online Judge — M1853](https://judge.hkoi.org/task/M1853) · File I/O (`node.in` / `node.out`), 1.000 s, 256 MB.

## Problem

Nodes 1..N are removed in order; before node i is removed, its current neighbours are made into a clique (fill-in). N ≤ 5×10^5, M ≤ 5×10^5. The statement asks for "the degree of node i in G_{i−1}", but the samples show the required value is node i's degree in the **full filled graph** (the chordal completion): in Sample 1, node 2's answer is 4 — its filled neighbours are 1, 3, 5, 6 — although node 1 has already been removed when node 2 is processed (its degree inside G_1 alone would be 3). All three samples match the full-filled-degree reading exactly.

## Samples

```
6 7 / 1-2 1-3 2-3 1-5 6-2 3-4 3-6 -> 3 4 5 3 5 4
4 2 / 1-2 3-4 -> 1 1 1 1
6 3 / 1-2 2-3 4-2 -> 1 3 2 2 0 0
```

## Answer

[solution.cpp](solution.cpp) — A pair (i, k) is a filled edge iff some original path joins them with all internal nodes < min(i, k). Writing S_j for the component of j in the original graph induced on {1..j}, the filled neighbours of j split into later ones, FL(j) = { k > j : k has an original neighbour in S_j }, and earlier ones, EF(j) = { h < j : S_h contains an original neighbour of j }.

- |FL(j)| for all j: a DSU sweep (adding j merges its earlier neighbours' components); each component carries its boundary set {later nodes adjacent to it} as a small-to-large merged hash set with a min-heap for lazily purging entries ≤ j.
- |EF(j)| for all j: the times h with w ∈ S_h are exactly the ancestor times of w's representative in the DSU merge tree, so EF(j) is the size of a union of ancestor chains of j's earlier neighbours, computed with the virtual-tree formula (chain lengths via binary lifting, minus LCA overlaps).

Verified against all three samples and a direct minimax-path computation of the filled degree on 200 random small graphs.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M2243 Yet Another RMQ

Source: [HKOI Online Judge — M2243](https://judge.hkoi.org/task/M2243) · Function task (C++17 only): implement `build(N, A, B, W)`, called once to preprocess a tree, and `query(A, B)`, called Q times to answer path maximum-edge queries. No stdin/stdout in the solution. Time limit 1.000 s, memory 256 MB.

## Problem

A tree has N vertices numbered from 1 to N (1 ≤ N ≤ 10⁵) and N−1 edges; the i-th edge connects A_i and B_i with weight W_i (1 ≤ W_i ≤ 10⁹). (The statement notes the tree is binary — every vertex has at most 3 edges — but the solution below works for any tree.) There are Q queries (1 ≤ Q ≤ 10⁵), each a pair of vertices (A, B); for each query, return the maximum edge weight on the unique path from A to B. The path from a vertex to itself is empty, so `query(A, A)` returns 0.

## Sample

`build(3, [1, 2], [2, 3], [3, 5])`, then `query(1, 3)` returns 5 (the path 1–2–3 uses edges of weights 3 and 5) and `query(2, 3)` returns 5.

## Answer

[solution.cpp](solution.cpp) — Binary lifting. The tree is rooted at vertex 1 and preprocessed with an iterative BFS (no recursion, so a path graph of 10⁵ vertices is safe): `depth[v]`, `up[k][v]` = the ancestor 2^k steps above v, and `mx[k][v]` = the maximum edge weight on that 2^k-step climb. A query lifts the deeper vertex to the common depth, then lifts both vertices together until they sit just below their lowest common ancestor, and finally takes the two last edges into the LCA — tracking the maximum edge weight throughout. Preprocessing is O(N log N), each query O(log N), memory O(N log N).

Testing: the sample run returns 5 and 5. Against a brute-force path enumeration, all-pairs queries (including same-vertex and adjacent pairs) match exactly on 1,200 random trees with N ≤ 60. At N = 10⁵ with Q = 10⁵ random queries, both a path graph and a random tree are preprocessed and answered well under a second in total.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

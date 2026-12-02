# M2213 Twin Cities

Source: [HKOI Online Judge — M2213](https://judge.hkoi.org/task/M2213) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB.

## Problem

There are two cities A and B, each a connected weighted undirected graph on N vertices with M edges (no self-loops or multi-edges). Vertex i of A carries a value a_i and vertex j of B carries a value b_j. Travelling along an edge costs its weight. Exactly once, you may teleport from any vertex i of A to any vertex j of B at cost |a_i − b_j|. Find the minimum total time to travel from vertex 1 of A to vertex 1 of B.

Input: N M; a line of a_1..a_N; a line of b_1..b_N; M lines of A edges (u v w); then M lines of B edges. Output the minimum time.

Constraints: 2 ≤ N ≤ 10^5; 1 ≤ M ≤ 3×10^5; 1 ≤ a_i, b_j, w ≤ 10^9.

## Sample

Input:
```
4 3
2 2 1 3
4 1 1 1
1 2 1
1 3 1
1 4 1
1 2 1
1 3 1
1 4 1
```
Output:
```
2
```
(Both graphs are stars centred at 1 with weight-1 edges. Teleport from vertex 1 of A (a = 2) to vertex 2 of B (b = 1): 0 + |2 − 1| + 1 = 2.)

## Answer

[solution.cpp](solution.cpp) — The three legs of the trip are independent except for the choice of teleport endpoints, so the answer is

min over i, j of distA[i] + |a_i − b_j| + distB[j],

where distA is the distance from vertex 1 in A and distB the distance to vertex 1 in B — two Dijkstra runs in int64. For the cross term, sort B's vertices by b value and precompute prefix minima of distB[j] − b_j and suffix minima of distB[j] + b_j. For each i, a binary search splits the sorted b values at a_i: vertices with b_j ≤ a_i contribute a_i + (distB[j] − b_j) via the prefix minima, and the rest contribute (distB[j] + b_j) − a_i via the suffix minima. Each query is O(log N), so the total is O((N + M) log N).

Testing: the sample matches exactly; 600 randomised small cases (N ≤ 12, connected graphs, Floyd–Warshall plus an O(N²) cross-term scan as reference) match exactly, including the edge cases of teleporting at vertex 1 for free and teleporting between far vertices; a random N = 10^5, M = 3×10^5 instance solves in well under a second.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

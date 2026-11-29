# M2321 Go to School By Bus

Source: [HKOI Online Judge — M2321](https://judge.hkoi.org/task/M2321)

## Problem

An undirected graph has nodes 0..N−1 and edges 0..M−1. Edge 0 joins U_0 and V_0 and its travel time T_0 is unknown, except that it is a positive integer with 1 ≤ T_0 ≤ W. Each other edge i has a given time T_i. Count the values of T_0 for which the number of distinct shortest paths from node 0 to node N−1 (two paths differ if their edge sequences differ), taken modulo 1,000,000,007, equals K.

Input: the first line is `N M K W`; the second line is `U_0 V_0`; each of the next M−1 lines is `U_i V_i T_i`.

Constraints: 2 ≤ N ≤ 10^5, 1 ≤ M ≤ 2×10^5, 1 ≤ T_i, W ≤ 10^9, 0 ≤ K < 1,000,000,007, U_i ≠ V_i. Time limit 1 s, memory 256 MB.

## Sample

Input:
```
4 6 2 5
0 3
0 1 2
1 3 2
0 2 2
2 3 2
1 2 3
```
Output: `1` (only T_0 = 5; the totals for T_0 = 1..5 are 1, 1, 1, 3, 2).

Same input with K = 3: output `1` (only T_0 = 4).

Input:
```
2 1 1 3
0 1
```
Output: `3`. With W = 10^9 instead, the output is `1000000000`.

## Answer

[solution.cpp](solution.cpp) — Delete edge 0 and run Dijkstra from node 0 and from node N−1, obtaining distances d0, d1 and shortest-path counts c0, c1 (counts propagated along tight edges in increasing-distance order; parallel edges are separate adjacency entries and are counted separately). Write D = d0[N−1] and C = c0[N−1] for the distance and path count without edge 0, P = d0[U_0] + d1[V_0], Q = d0[V_0] + d1[U_0], p = min(P, Q). For T_0 = t, a shortest path through edge 0 has length p + t, and the number of such paths does not depend on t: it is cntUse = c0[U_0]·c1[V_0] (when P attains p) plus c0[V_0]·c1[U_0] (when Q attains p), because a shortest walk never repeats the positive-weight edge 0, so its two halves are shortest paths of the graph without edge 0. The total number of shortest paths is therefore a step function of t: cntUse when t < D − p, C + cntUse when t = D − p, and C when t > D − p (with the obvious degenerate regimes when D or p is infinite). The answer counts the integers t ∈ [1, W] in whichever regimes match K — no iteration over t, so W = 10^9 is fine. Verified against all four samples and against a brute force that literally tries every T_0 ∈ [1, W] and counts shortest paths by Dijkstra enumeration, on 600 random small graphs (2,789 (graph, K) checks, including parallel edges, unreachable targets and K = 0), with no mismatches; runs in ~0.2 s on a random maximum-size instance.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

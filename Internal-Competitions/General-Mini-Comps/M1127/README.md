# M1127 Minimum Spanning Tree

Source: [HKOI Online Judge — M1127](https://judge.hkoi.org/task/M1127) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB.

## Problem

Given an undirected weighted graph with N vertices and M edges (line i of the edge list is `u_i v_i w_i`), print the total weight of a minimum spanning tree. (1 ≤ N, M ≤ 10^6; 1 ≤ w_i ≤ 10^9.)

Sample: the 7-vertex, 10-edge graph in the statement → `25` (MST edges of weight 1, 2, 3, 4, 5, 10).

## Answer

[solution.cpp](solution.cpp). Kruskal's algorithm with a disjoint-set union; the total is accumulated in 64 bits. The statement never says the graph is connected; if it is not, this solution outputs the weight of the minimum spanning forest. Validated against a Prim reference implementation on 100 random connected graphs (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

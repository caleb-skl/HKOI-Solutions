# M2422 Cut Link Tree

Source: [HKOI Online Judge — M2422](https://judge.hkoi.org/task/M2422) · Time limit: 1.000 s · Memory limit: 256 MB · C++20 only

## Problem

Alan has a tree with N nodes. He cuts exactly K edges, splitting the tree into K+1 components, then chooses exactly one node in each component and merges all the chosen nodes into a single new node A (every edge incident to a chosen node becomes incident to A; cut edges are not restored). The result is again a tree T'. Output the minimum possible diameter of T'.

## Input

First line: N K. Then N−1 lines U_i V_i.

## Output

One integer: the minimum possible diameter of T'.

## Samples

Input:
```
6 1
1 2
2 3
3 4
4 5
5 6
```
Output:
```
2
```
(Cut the edge (3, 4) and link nodes 2 and 5.)

Input:
```
12 2
1 2
1 3
3 4
3 5
3 6
5 7
5 8
5 9
6 10
6 11
11 12
```
Output:
```
4
```

## Constraints

0 ≤ K < N ≤ 10^5. Subtasks: (1) 6 pts: N = 2^K; (2) 15 pts: N ≤ 20; (3) 9 pts: the tree is a path; (4) 22 pts: N ≤ 100; (5) 29 pts: N ≤ 1000; (6) 19 pts: no additional constraints.

## Answer

[solution.cpp](solution.cpp) — For each component, choosing a centre is optimal: its internal contribution to the merged diameter is exactly its own diameter D_i whatever node is chosen (the two largest distances from any node sum to at least D_i), and cross-component paths go through A, so with radii R_i = ⌈D_i/2⌉ the merged diameter is max(D_1, R_(1) + R_(2)). This equals D_1 except when two components share the same odd maximum diameter, when it is D_1 + 1. The solver binary-searches D*, the smallest D for which the tree splits into exactly K+1 components of diameter at most D (a bottom-up greedy gives the minimum component count for a diameter bound; larger counts up to N follow by splitting). If D* is even, that is the answer; if D* is odd, a two-mode greedy DP (one component allowed diameter D*, the rest at most D*−1, tried from the diameter endpoints and the centre) decides between D* and D*+1. Verified on both samples and against exhaustive search (all cut sets and all choices of nodes, merged tree built explicitly) on hundreds of random small trees.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under Creative Commons Attribution-ShareAlike 4.0 International licence.*

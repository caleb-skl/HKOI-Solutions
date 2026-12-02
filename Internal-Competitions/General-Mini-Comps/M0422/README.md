# M0422 Christmas Tree

Source: [HKOI Online Judge — M0422](https://judge.hkoi.org/task/M0422) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

A tree of N nodes (1 ≤ N ≤ 20,000). Put one bulb on each node; a bulb's type is its positive-integer cost, adjacent nodes must receive different types, and the total cost is minimised — the minimum-sum colouring of the tree, where the colour of a node is its cost. Print the minimum total.

Sample: the 8-node tree with edges 1-2, 3-1, 1-4, 5-6, 1-5, 5-7, 5-8 → `11` (a plain two-colouring would give 12; the optimum uses a 3 on one node to free more 1s).

## Answer

[solution.cpp](solution.cpp). By Kubicka's theorem, some optimal sum colouring of an n-node tree uses at most log₂(n) + 1 colours, so a palette of 22 colours is ample for N ≤ 20,000. Root the tree (iteratively, so deep chains are safe) and DP over colours: dp[v][c] = c + Σ_children min_{c'≠c} dp[child][c'], using each child's two smallest values for an O(K) transition per colour. O(N·K²). Verified against exhaustive colouring search on small trees; the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

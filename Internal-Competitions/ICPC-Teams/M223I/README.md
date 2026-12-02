# M223I Independent Set

Source: [HKOI Online Judge — M223I](https://judge.hkoi.org/task/M223I) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given a tree with N vertices (1 ≤ N, K ≤ 3000), vertex i having value A_i (−10⁹ ≤ A_i ≤ 10⁹), find the maximum total value of an independent set of at most K vertices.

Sample: N = 5, K = 3, A = 4 6 3 2 5, edges 1-2, 1-3, 2-4, 2-5 → 11 (vertices 1, 4, 5).

## Answer

[solution.cpp](solution.cpp). Root the tree and knapsack-merge children with two states per vertex — chosen (children must be unchosen) or not — tracking the best value for each exact count up to K; merges are capped by subtree sizes, giving O(N·K) overall. Values may be negative, and choosing nothing is allowed, so the answer is at least 0. Verified on the sample and 200 random tiny trees against subset enumeration.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M0642 Cells

Source: [HKOI Online Judge — M0642](https://judge.hkoi.org/task/M0642) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Cells form a rooted tree (root 0), numbered in BFS order: the offspring of a cell form one consecutive block of IDs, blocks ordered by parent ID. Only the offspring counts Cᵢ of the first N cells are given (1 ≤ N ≤ 300,000, 0 ≤ Cᵢ ≤ 100; total cells = 1 + ΣCᵢ ≤ 2,000,000). Answer M ≤ 200,000 queries "is cell a an ancestor of cell b?" (a cell is not its own ancestor) with `Yes` or `No` per line.

Samples: C = 3 2 1 1 0 2 with queries (0,1) (2,4) (3,5) (1,8) (6,9) → `Yes No No Yes No`; C = 2 0 3 0 1 with queries (2,6) (1,6) (2,3) (3,5) → `Yes No Yes No`.

## Answer

[solution.cpp](solution.cpp). Children of cell i start at ID 1 + (C₀ + … + Cᵢ₋₁), so the tree is stored implicitly. A subtree is **not** a contiguous range in BFS order (in sample 1, cell 1's descendants are {1, 4, 5, 8, 9}), so ancestor queries are answered with DFS entry/exit times computed by an iterative traversal: a is an ancestor of b iff a ≠ b, tin[a] ≤ tin[b] and tout[b] ≤ tout[a]. Verified against a parent-pointer walk on 60 random valid trees; both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

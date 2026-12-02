# M0832 Cut the Trees

Source: [HKOI Online Judge — M0832](https://judge.hkoi.org/task/M0832) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

An N × M forest grid gives the number of trees in each cell. Find the largest axis-aligned square whose total tree count is at most K, and print its side length. Input: N M K (1 ≤ N, M ≤ 1,000; 1 ≤ K ≤ 500), then the grid.

Samples (same 4 × 6 grid): K = 10 → `3` (a 3 × 3 block of 1s sums to 9; every 4 × 4 placement exceeds 10); K = 100 → `4`.

## Answer

[solution.cpp](solution.cpp). Tree counts are non-negative, so feasibility is monotone in the side length: binary search the largest feasible side, testing all squares of a given side in O(N·M) with a 2D prefix sum. If no single cell is at most K the answer is 0 (the statement does not name this case; 0 is the natural reading). Verified against brute force over all squares on 60 random grids (0 mismatches); both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

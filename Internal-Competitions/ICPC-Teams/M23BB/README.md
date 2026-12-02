# M23BB Bocchi the Mod!

Source: [HKOI Online Judge — M23BB](https://judge.hkoi.org/task/M23BB) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given N (1 ≤ N ≤ 2×10⁵), K (1 ≤ K ≤ 10¹⁸) and A_i with 0 ≤ A_i < K, find the maximum possible value of (S mod K) over all non-empty contiguous segments with sum S; among segments achieving it, take the longest length. Output the maximum value and that length.

Samples: `5 10` / `4 7 6 0 5` → `8 4` (the segment 7, 6, 0, 5 sums to 18 ≡ 8); ten 3s with K = 6 → `3 9`.

## Answer

[solution.cpp](solution.cpp). With prefix sums P_t = (A_1 + … + A_t) mod K, a segment (l+1..r) has value (P_r − P_l) mod K. For fixed r, if any earlier prefix value exceeds P_r, the best partner is the smallest such value: the wrap-around value K − (P_l − P_r) always beats every non-wrapping value P_r − P_min, because their difference is K − (P_l − P_min) > 0. Otherwise the best partner is the global minimum prefix value. For the chosen value, its earliest occurrence gives the longest length. A Fenwick tree over the compressed prefix values tracks which values are present and finds successors by order statistics; each position costs O(log N), with 64-bit residues throughout. Verified on both samples and 300 random small arrays against an O(N²) brute force.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

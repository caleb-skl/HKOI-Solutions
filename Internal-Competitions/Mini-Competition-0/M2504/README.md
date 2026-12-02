# M2504 Psyche's Wardrobe

Source: [HKOI Online Judge — M2504](https://judge.hkoi.org/task/M2504) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Given N, M, K ≤ 50, output the largest D and an ordering of all NMK outfits (a, b, c) such that within every block of D consecutive days, all a-values are distinct, all b-values are distinct and all c-values are distinct. Any valid output is accepted (special judge).

Samples: `2 1 3` → D = 1 (only one pair of trousers, so no block of 2 can have distinct b); `2 2 2` → D = 2.

## Answer

[solution.cpp](solution.cpp). D = min(N, M, K) is an upper bound (a block needs D distinct values per coordinate) and is achievable: driving on the smallest coordinate, say N, group the triples by (b − a mod M, c − a mod K). Each group has exactly one triple per a ∈ [0, N), and within a group the b's are N distinct residues mod M and the c's N distinct residues mod K (using N ≤ M, K). Groups have size exactly D, so printing group by group makes the groups the blocks. The other two cases are symmetric. Verified by a checker over all (N, M, K) ∈ [1, 6]³ plus the samples.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

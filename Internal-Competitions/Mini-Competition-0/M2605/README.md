# M2605 Valentine Messengers

Source: [HKOI Online Judge — M2605](https://judge.hkoi.org/task/M2605) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Messenger i must make Uᵢ/Dᵢ/Lᵢ/Rᵢ instructed steps, but an instruction for direction S_k (S = UDLR) may be misread as T_{i,k}, where T_i is a permutation of UDLR; each step independently may or may not be misread. For each of N messengers, count how many of M lovers (duplicate entries counted separately) sit at a reachable final destination. N, M ≤ 10⁵; counts ≤ 5×10⁴; lover coordinates within ±5×10⁴.

## Answer

[solution.cpp](solution.cpp). With m_k the number of misreads of instruction k, the destination is base + Σ m_k δ_k, δ_k = e(T_{i,k}) − e(k), 0 ≤ m_k ≤ count_k — a lattice zonotope. Its points are exactly those inside the four strips given by the min/max of x, y, x+y, x−y over the zonotope, plus a parity condition: if any δ_k is diagonal, x + y ≡ base_x + base_y (mod 2); otherwise x ≡ base_x and y ≡ base_y (mod 2). (Verified exhaustively against brute force for all 24 remappings.) The δ's span at most 3 of the 4 direction lines — an L↔R flip together with a U↔D flip blocks one diagonal — so 3 strips suffice, and counting lovers becomes a 3D orthogonal range count per (strip-triple, parity-class) group, done offline with CDQ divide and conquer. All three samples (including the large-count third) and 145 random brute-forced cases pass.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

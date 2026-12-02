# M2133 Decoding Fibonacci

Source: [HKOI Online Judge — M2133](https://judge.hkoi.org/task/M2133) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams). From 2021 Mini Competition III.

## Problem

With F_1 = F_2 = 1 extended to all integer indices by the recurrence, and G_k = Σ_i a_i · F_{k + b_i} (1 ≤ N ≤ 10⁴, 1 ≤ a_i ≤ 10⁹, −10⁹ ≤ b_i ≤ 10⁹ distinct), write G_k = Σ_{j=1}^{M} F_{k + c_j} for all k with M minimal, and among all such representations output the lexicographically largest non-increasing sequence c_1 ≥ … ≥ c_M.

Samples: (a, b) = (3, 3), (1, 2) → M = 2, "5 3"; (50, 2) → M = 4, "10 4 0 −6".

## Answer

[solution.cpp](solution.cpp). Filed from the holding area, where it was solved on 29 Nov 2026 before this task's group placement was known; the statement was re-verified against the live page on 30 Nov 2026 (identical across six loads). Every such G is determined by the pair (U, V) with G_k = U·F_k + V·F_{k+1}; a multiset of shifts is then built greedily — repeatedly merging equal shifts (2F_{k+c} = F_{k+c−2} + F_{k+c+1}) and splitting (F_{k+c} = F_{k+c−1} + F_{k+c−2}) toward a canonical form — with lexicographic maximality resolved by a final case analysis on the two largest shifts. The (U, V) values reach ~10²⁹ and are carried in __int128. Re-validated here on both samples and 60 random small cases against a brute-force multiset search checking minimality and lexicographic order.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

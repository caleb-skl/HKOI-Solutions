# M1832 Defending Earth

Source: [HKOI Online Judge — M1832](https://judge.hkoi.org/task/M1832) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Count the assignments (x_1, …, x_N) with 0 ≤ x_i ≤ a_i and Σ x_i = S, where N ≤ 16 and S, a_i ≤ 10⁹, modulo 1,000,000,007. (The lower bound 0 is implicit in the statement, shown by the samples.)

Samples: (a = 1 2 4, S = 5) → 5; (a = 1 2 3 4 5, S = 13) → 14 — the printed explanation lists (0, 2, 3, 4, 4) twice and omits one tuple, a slip in the statement, but the count 14 is correct; (a = 10 20 30 40 50, S = 130) → 9911.

## Answer

[solution.cpp](solution.cpp). Inclusion–exclusion over the caps: Σ_T (−1)^|T| · C(S − Σ_{i∈T}(a_i + 1) + N − 1, N − 1) over all 2^N subsets. The binomial has numerator degree N − 1 ≤ 15 and is evaluated mod 1e9+7 as a product of consecutive terms over (N−1)! — valid for huge S by Lucas since N − 1 < MOD. Verified on all three samples, 80 random small instances against tuple enumeration, and 40 more against DP counting.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

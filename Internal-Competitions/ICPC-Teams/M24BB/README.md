# M24BB Brilliant Mathematician

Source: [HKOI Online Judge — M24BB](https://judge.hkoi.org/task/M24BB) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

With the "addition" A/B + C/D = (A+C)/(B+D), choose exactly K of N given fractions (1 ≤ K ≤ N ≤ 10⁵, 0 ≤ A_i ≤ 10⁹, 1 ≤ B_i ≤ 10⁹) to maximise (Σ chosen A_i) / (Σ chosen B_i). Print the maximum ratio (error ≤ 10⁻⁶ under |a − b| / max(1, b)).

Samples: fractions 3/5, 4/7, 2/1, 0/10, 65/101 with K=2 → 5/6 ≈ 0.8333333333 (choose the 1st and 3rd); 2/1, 4/3, 6/5, 8/7, 10/9, 12/11 with K=3 → 4/3 ≈ 1.3333333333.

## Answer

[solution.cpp](solution.cpp). Fractional optimisation by binary search: for a candidate ratio λ, some K-subset achieves ratio ≥ λ iff the sum of the K largest values of A_i − λ·B_i is ≥ 0 (found in O(N) with `nth_element`). The check is monotone in λ, so 80 iterations of binary search pin the optimum far beyond the required tolerance. Verified on both samples and against exact rational brute force over all K-subsets on 200 random small cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

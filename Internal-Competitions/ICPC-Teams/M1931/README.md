# M1931 Subset Subset Subset Sum

Source: [HKOI Online Judge — M1931](https://judge.hkoi.org/task/M1931) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given N (1 ≤ N ≤ 10) and v_1, …, v_4 (each 1..1000), consider all triples of sets S_1 ⊆ S_2 ⊆ S_3 ⊆ {1, …, N}. For x ∈ {1, …, N}, f is v_i for the smallest i with x ∈ S_i, or v_4 if x ∉ S_3. Compute the sum of f over all triples and all x.

Sample: N = 3, v = (1, 1, 1, 2) → 240.

## Answer

[solution.cpp](solution.cpp). Each element independently chooses one of four levels (in S_1 / only in S_2 / only in S_3 / in none), and every combination of levels gives a unique nested triple, so for fixed x and level there are 4^(N−1) triples. The answer is the closed form N · 4^(N−1) · (v_1 + v_2 + v_3 + v_4) — for the sample, 3 · 16 · 5 = 240. Verified on the sample and 100 random instances against direct enumeration of all level assignments.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

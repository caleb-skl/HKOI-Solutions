# M1837 Grid Exploration

Source: [HKOI Online Judge — M1837](https://judge.hkoi.org/task/M1837) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A robot on an infinite grid repeats an instruction string S of length N (characters L/R/U/D), one step per second, for M days (86400·M steps in total). Over all 4^N possible strings S, how many distinct ending positions are there? T ≤ 100 test cases, N ≤ 256, M ≤ 10000.

Samples: (N, M) = (1, 10) → 4; (2, 1) → 9.

## Answer

[solution.cpp](solution.cpp). Position j of S is executed c_j = ⌊K/N⌋ or ⌈K/N⌉ times (K = 86400·M), so the endpoint is Σ c_j · dir(S[j]). Rotating coordinates to s = row + col and d = row − col, each position contributes c_j·(σ, τ) with (σ, τ) ranging over all four sign pairs — one per direction — so s and d vary independently over the set {K − 2t : t a subset sum of the c_j}, all of the same parity, and the answer is the square of that set's size. The subset sums of {q+1 (×r), q (×N−r)} form disjoint intervals [qw + u_min(w), qw + u_max(w)] for w = 0..N, which are counted directly. Verified on both samples and by enumerating all instruction strings for small (N, M), including cases with K mod N ≠ 0.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

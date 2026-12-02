# M1937 Four-Factor Product

Source: [HKOI Online Judge — M1937](https://judge.hkoi.org/task/M1937) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams). Author: kctung. From 2019 Mini Competition III.

## Problem

Count pairs (i, j), i < j, such that a_i · a_j has exactly four positive divisors, with N ≤ 3×10⁵ and 2 ≤ a_i ≤ 10⁷.

Samples: 2 3 5 7 → 6 (every pair); 2 4 8 16 → 1 (only 2 × 4 = 8).

## Answer

[solution.cpp](solution.cpp). τ(x) = 4 iff x = p³ or x = p·q for distinct primes p, q. For a product of two integers ≥ 2 this leaves only two patterns: two distinct primes, or a prime p together with p² — any a_i with Ω(a_i) ≥ 3, or of the form p²q or p³, can never take part. A smallest-prime-factor sieve up to 10⁷ classifies each a_i, and the answer is C(#primes, 2) − Σ_p C(cnt_p, 2) + Σ_p cnt_p · cnt_{p²}. Verified on the samples and 100 random small arrays against direct divisor counting.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

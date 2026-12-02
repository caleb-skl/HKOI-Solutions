# M1911 Neat Decimals

Source: [HKOI Online Judge — M1911](https://judge.hkoi.org/task/M1911) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB.

## Problem

Given K, N and B, find integers a_1 ≤ a_2 ≤ … ≤ a_K, all ≥ 0, such that

- a_1 + a_2 + … + a_K = N,
- for every i, a_i / N is a terminating decimal when written in base B,
- a_K − a_1 is minimised.

Output any such sequence (one is guaranteed to exist).

Input: one line with K, N, B. Constraints: 1 ≤ K ≤ 100; 1 ≤ N ≤ 10^18; 2 ≤ B ≤ 10^18.

Note: in the same research session the task page also served a different variant A — a decision problem asking whether the base-B representation of N with exactly K digits is strictly decreasing — whose stated input order contradicted its own samples. The variant above (variant B) was the live, self-consistent one and is what the solution implements.

## Sample

Input:
```
2 15 10
```
Output:
```
6 9
```
(6/15 = 0.4 and 9/15 = 0.6 in base 10; (3, 12) and (0, 15) also satisfy the first two conditions but have a larger spread.)

Further samples: `2 14 10` → `7 7`; `3 14 7` → `4 4 6` (4/14 = 0.2 and 6/14 = 0.3 in base 7).

## Answer

[solution.cpp](solution.cpp) — A fraction a/N terminates in base B iff the reduced denominator's prime factors all divide B. Write N = u·w where u = Π_{p | B} p^{v_p(N)} is the part of N built only from primes dividing B, so w is coprime to B. The w-part of the denominator can only be cancelled if w | a, and that condition is also sufficient, so every a_i must be a multiple of w: a_i = w·b_i with Σb_i = u. Spreading u over K non-decreasing integers as evenly as possible — ⌊u/K⌋ for the first K − (u mod K) entries, ⌈u/K⌉ for the rest — gives spread 0 when K | u and w otherwise, which is optimal.

Only the distinct prime factors of B are needed: factor B (≤ 10^18) with deterministic Miller–Rabin for 64-bit integers plus Pollard's rho, then divide each such prime out of N to get w (and u = N/w).

Testing: the three samples match exactly. A Python checker verified 3,000 random small cases (K ≤ 12, N, B ≤ 10^6) and 60 constructed large cases (N, B up to 10^18 built from known prime factors, including a prime factor above 10^12), confirming the output is non-decreasing, sums to N, has every term divisible by an independently computed w, attains the optimal spread, and that every a_i/N really terminates. Edge cases covered: K = 1, K > N (some a_i = 0), N = 1, N = B, N coprime to B (forcing (0, …, 0, N)), B a prime power, and B = 2. Factoring the semiprime 999999866000004473 = 999999937 × 999999929 takes ~20 ms per run, well within limits.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

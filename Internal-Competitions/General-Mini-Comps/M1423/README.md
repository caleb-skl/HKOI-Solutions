# M1423 Magic Prime

Source: [HKOI Online Judge — M1423](https://judge.hkoi.org/task/M1423) · Standard I/O.

## Problem

For an integer s, f(s) is the number of magical prime factors of s minus the number of non-magical ones, counted with multiplicity (the non-magical primes are exactly the given list b; f(1) = 0). The magic value of an array is Σ f(a_i). One operation: choose a prefix a_1..a_r and divide every element of it by g = gcd(a_1, …, a_r). Operations may be repeated any number of times. Maximise the magic value. (n, m ≤ 3000, a_i, b_i ≤ 10^9.)

## Answer

[solution.cpp](solution.cpp). Using a radius more than once is useless (after one use the prefix gcd is 1), and processing the used radii in decreasing order shows the result depends only on the *set* S of radii: a_i finally loses, for each prime p, exactly μ_{R(i)}(p) prime factors, where μ_r(p) is the exponent of p in the prefix gcd G_r = gcd(a_1..a_r) and R(i) is the smallest used radius ≥ i. The total gain over the initial value F_0 is therefore Σ_i A_{R(i)} with A_r = −f(G_r). Positions split into blocks (r_{t−1}, r_t] contributing A_{r_t} per position, plus an uncovered tail contributing 0, so the best gain is the DP dp[r] = A_r·r + max_{prev<r} (dp[prev] − A_r·prev), dp[0] = 0, and the answer is F_0 + max(0, max_r dp[r]). Factorisation by trial division with all primes up to √10^9.

Validated against exhaustive search over all reachable arrays on 200 tiny instances (0 mismatches). Samples: → −2 and → 10.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

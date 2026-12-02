# M25DB Sum Divisors

Source: [HKOI Online Judge — M25DB](https://judge.hkoi.org/task/M25DB) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

For each of T test cases (T ≤ 10⁵), given N (1 ≤ N ≤ 10¹⁸), count the integers x with 1 ≤ x ≤ N whose sum of divisors σ(x) is odd.

Sample: N = 5 → 3; N = 11 → 5; N = 734 → 46. (The first such integers are 1, 2, 4, 8, 9.)

## Answer

[solution.cpp](solution.cpp). σ is multiplicative; σ(2^e) is always odd, and for odd primes σ(p^e) is a sum of e+1 odd terms, hence odd iff e is even. So σ(x) is odd iff every odd prime appears with even exponent in x, i.e. x = 2^a · (odd square) — a perfect square when a is even, twice a perfect square when a is odd. The two families are disjoint, so the answer is ⌊√N⌋ + ⌊√(N/2)⌋, computed with an exact integer square root. Verified against direct σ computation for all N ≤ 3000 and against Python's `math.isqrt` at 10¹⁸ scale.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M2451 Fractional Programming

Source: [HKOI Online Judge — M2451](https://judge.hkoi.org/task/M2451) · Function task (C++20): implement `fractional(N, M, K)`, returning `std::optional<std::vector<std::pair<long long, long long>>>` — the list of pairs, or `std::nullopt` (the grader then prints "Impossible"). The page prints the signature with `int` parameters.

## Problem

Given N, M, K, find a list of exactly K pairs (A_i, B_i) such that:

- 1 ≤ A_i, B_i ≤ 10^18, gcd(A_i, B_i) = 1, and B_i does not divide A_i;
- the pairs are chained: A_{i+1} = B_i;
- writing F_i = A_i / B_i, the following procedure, started at N, ends at M: repeatedly find the first F_i such that the current value × F_i is an integer and replace the current value by that product; the procedure stops when no F_i applies. It must stop at exactly M, after at most K replacements, and the current value must never exceed 10^18.

Constraints: 1 ≤ N, M ≤ 10^9, 1 ≤ K ≤ 10^6, up to T ≤ 500 test cases (one call each). The answer is not unique.

Note on the semantics: the procedure has to *stop* at M, not merely pass through it — this is what the second sample forces. For 6 → 18 with K = 2, the list (9, 2), (2, 3) would pass through 18 (6 → 27 → 18) but 2 still divides 18, so the procedure would continue; the official answer is Impossible.

## Sample

Input (per test case):
```
15 21 2
```
Output:
```
2
7 16
16 5
```
(15 × 16/5 = 48, then 48 × 7/16 = 21, and at 21 neither fraction applies. The explanation checks 15 = 7 × 2 + 1, 21 = 16 × 1 + 5, 16 = 5 × 3 + 1.)

Input:
```
6 18 2
```
Output:
```
Impossible
```

## Answer

[solution.cpp](solution.cpp) — A complete characterisation. If N | M and N < M, impossible for every K: the first pair that ever applies has B_i | N, hence B_i | M, so it would still apply at M and the procedure could not stop there. If N = M, one inert pair (1, p) with p a large prime not dividing N works (nothing ever applies). Otherwise, with g = gcd(N, M), N = g·n′, M = g·m′: applying the pairs in reverse list order along a chain telescopes the visited values to s·v_j, so the single pair (m′, n′) works whenever n′ ∤ g (it stops at M iff n′ ∤ M). When n′ | g — where K = 1 is impossible, as (m′, n′) is the only candidate pair — use s = 1 with a large prime p just below 10^18 in between: (M, p), (p, N); the second pair applies first, then the first, and at M neither applies. The remaining pairs up to exactly K are inert padding (prev, B) with B alternating 2^59 and 3^37 (or a fresh large prime), each coprime to prev, not dividing prev, and never dividing a visited value. Verified with a harness that simulates the procedure exactly as defined above: both samples, edge cases (N = M, N = 1, K = 1, K = 10^6), 30,000 random cases across all regimes, and a brute-force cross-check over all lists with entries ≤ 80 for N, M ≤ 10, K ≤ 2 — no mismatches.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

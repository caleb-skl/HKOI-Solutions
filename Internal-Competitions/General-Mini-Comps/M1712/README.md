# M1712 Subsequence Product

Source: [HKOI Online Judge — M1712](https://judge.hkoi.org/task/M1712) · Standard I/O, 1.0 s, 256 MB.

## Problem

Given a sequence A_1..A_N and an integer M, count the subsequences (distinguished by the set of indices kept) whose product is exactly M. Constraints: 1 ≤ N ≤ 10^5, 1 ≤ M ≤ 10^6, 1 ≤ A_i ≤ 10^6. No modulus is given.

## Sample

```
4 6 / 1 2 2 3 -> 4
```

(the subsequences 2×3 using either 2, each optionally including the 1.)

## Answer

[solution.cpp](solution.cpp) — Every element of a product-M subsequence divides M, so a subset DP over the divisors of M suffices (at most 240 of them): dp[d] = number of subsequences with product d, seeded dp[1] = 1; each A_i dividing M updates dp[d] += dp[d / A_i] over divisors d in descending order. Because there is no modulus, the count can have tens of thousands of digits (e.g. 2^100000 for all-ones with M = 1), so dp entries are arbitrary precision — a minimal base-1e9 unsigned integer with addition and printing (boost is not available in this build environment). Note: the seed counts the empty subsequence when M = 1; the statement ("deleting zero or more elements") does not exclude it and never says "non-empty" — this is the literal reading. Verified against the sample, brute-force subset enumeration on 300 random small cases, and the exact value 2^60 for sixty 1s.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

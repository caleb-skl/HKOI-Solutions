# M1713 Biscuit Clicker

Source: [HKOI Online Judge — M1713](https://judge.hkoi.org/task/M1713) · Standard I/O, 1.0 s, 256 MB. Special judge: an answer within 10^-6 seconds of the optimum is accepted; times are computed in double precision.

## Problem

You produce 1 biscuit per second. Upgrade i costs C_i biscuits and raises the production rate; each upgrade can be bought at most once. Choose a subset of upgrades and an order to buy them in to minimise the time until K biscuits are in the bank. Output the number of upgrades bought and one optimal order. Constraints: 1 ≤ N ≤ 13, 1 ≤ K ≤ 10^18, 1 ≤ C_i, P_i ≤ 10^9.

## Samples

```
5 100 / (1,5) (3,2) (7,5) (4,1) (5,1) -> order 1 2 3, total 4.3 s
13 49 / ... -> order 2 1 13 5 6 8 4 10 ("the only solution")
```

## Answer

[solution.cpp](solution.cpp) — **The rate mechanic is multiplicative, despite the wording.** The statement says an upgrade "increases your production rate by P_i", but Sample 1's explanation computes with rates 1 → 5 → 10 → 50 for P = 5, 2, 5 (waits 1/1, 3/5, 7/10, then 100/50 = 2 s; total 4.3 s) — each purchase multiplies the rate by P_i, and Sample 2's stated order is likewise consistent only with multiplication. Model: buy each upgrade the moment the bank reaches its cost (the bank hits exactly C_i, leaving 0), so for a fixed order the total time is Σ C_{π(i)} / rate_{i−1} + K / rate_final, where rate is the product of the bought P's — order-independent for a fixed set. With N ≤ 13, DP over subsets: dp[mask] = minimum time to buy exactly the set mask; the answer minimises dp[mask] + K / rate[mask]; parent pointers reconstruct one optimal order. Verified: reproduces both samples exactly (including Sample 2's claimed unique order), and the achieved time matches brute-force optimisation over all subsets and orders on 120 random small cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

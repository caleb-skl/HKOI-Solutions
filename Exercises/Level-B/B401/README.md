# B401 — Combinations

Source: https://judge.hkoi.org/task/B401 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

For each of T test cases, given nonnegative integers N and K with K ≤ N, compute the number of ways to choose K distinct integers from 1 to N — the binomial coefficient C(N, K) — modulo 10^9 + 7.

## Input

The first line contains an integer T, the number of test cases. Each of the following T lines contains two nonnegative integers N_i and K_i.

## Output

Output T lines, one per test case: C(N_i, K_i) mod (10^9 + 7).

## Samples

Sample 1 input:
```
4
4 2
5 3
5 0
98 76
```
Sample 1 output:
```
6
10
1
934315558
```

## Constraints

1 ≤ T ≤ 2 × 10^5; 0 ≤ K_i ≤ N_i ≤ 2 × 10^5.

## Notes

Factorials and inverse factorials up to the largest N are precomputed once, after which each of the up to 2 × 10^5 cases is O(1).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

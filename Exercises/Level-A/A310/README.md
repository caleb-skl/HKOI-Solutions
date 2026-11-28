# A310 — DP Optimization: Partial Sum

Source: https://judge.hkoi.org/task/A310 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an array a of length N and an integer K, count the arrays A of length N with Σ A_i = K and 0 ≤ A_i ≤ a_i for all i. Output the count modulo 1,000,000,007.

## Input

The first line contains two integers N and K (1 ≤ N ≤ 100, 0 ≤ K ≤ 10^5). The second line contains N integers a_1, ..., a_N (0 ≤ a_i ≤ K).

## Output

Output the number of arrays A, modulo 10^9 + 7.

## Samples

Sample 1 input:
```
3 4
1 2 3
```
Sample 1 output:
```
5
```

Sample 2 input:
```
1 10
9
```
Sample 2 output:
```
0
```

Sample 3 input:
```
4 100000
100000 100000 100000 100000
```
Sample 3 output:
```
665683269
```

## Constraints

1 ≤ N ≤ 100; 0 ≤ K ≤ 10^5; 0 ≤ a_i ≤ K.

## Notes

Bounded knapsack counting: each element contributes a bounded number of units, and the transition for one cap is a sliding window over the previous row, evaluated with prefix sums in O(K) per element — O(N·K) overall instead of O(N·K²).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

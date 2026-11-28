# A311 — DP Optimization: Monotone Queue

Source: https://judge.hkoi.org/task/A311 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an array A of length N and an integer M, choose indices 1 = P_1 < P_2 < ... < P_K = N with P_i − P_{i−1} ≤ M for all i ≥ 2, maximising the sum of A_{P_i}.

## Input

The first line contains two integers N and M (1 ≤ M < N ≤ 10^5). The second line contains N integers A_1, ..., A_N (−10^9 ≤ A_i ≤ 10^9).

## Output

Output an integer, the maximum sum.

## Samples

Sample 1 input:
```
3 2
-10 -10000 30
```
Sample 1 output:
```
20
```

Sample 2 input:
```
5 2
1 -2 -10 4 3
```
Sample 2 output:
```
6
```

## Constraints

1 ≤ M < N ≤ 10^5; −10^9 ≤ A_i ≤ 10^9.

## Notes

dp[i] = A_i + max{ dp[j] : i − M ≤ j < i }; the sliding maximum over the last M dp values is maintained with a monotone deque in overall O(N).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

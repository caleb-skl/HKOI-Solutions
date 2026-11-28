# A312 — DP Optimization: Convex Hull Trick

Source: https://judge.hkoi.org/task/A312 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given two arrays A (strictly increasing) and B (strictly decreasing), both of length N. Choose indices 1 = P_1 < P_2 < ... < P_K = N minimising Σ_{i=1}^{K−1} B_{P_i} × A_{P_{i+1}}.

## Input

The first line contains one integer N (2 ≤ N ≤ 10^5). The second line contains N integers A_1 < A_2 < ... < A_N (each between 1 and 10^9). The third line contains N integers B_1 > B_2 > ... > B_N (each between 1 and 10^9).

## Output

Output an integer, the minimum required value.

## Samples

Sample 1 input:
```
5
1 2 3 4 5
5 4 3 2 1
```
Sample 1 output:
```
25
```

Sample 2 input:
```
6
1 2 3 10 20 30
6 5 4 3 2 1
```
Sample 2 output:
```
138
```

## Constraints

2 ≤ N ≤ 10^5; 1 ≤ A_1 < ... < A_N ≤ 10^9; 10^9 ≥ B_1 > ... > B_N ≥ 1.

## Notes

dp[j] = min over i < j of (dp[i] + B_i·A_j): a lines container where line i has slope B_i and intercept dp[i]. Slopes are inserted in strictly decreasing order (B decreases) and queries A_j increase, so the lower hull is maintained in a deque with integer cross-multiplication — no floating point.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

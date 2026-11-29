# M2311 Vermilion CD

Source: [HKOI Online Judge — M2311](https://judge.hkoi.org/task/M2311) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an array A of length N and a positive integer K, answer Q queries (L_i, R_i): count the subarrays A[l..r] with L_i ≤ l ≤ r ≤ R_i whose gcd is at most K.

## Input

First line: N K. Second line: A_1 … A_N. Third line: Q. Then Q lines, each with L_i R_i.

## Output

For each query, one line with the count.

## Samples

Input:
```
5 2
1 2 4 6 3
3
1 5
4 5
2 4
```
Output:
```
11
0
4
```
(For [6, 3] every subarray has gcd 3 or more; for [2, 4, 6] the qualifying subarrays are [2], [2, 4], [4, 6] and [2, 4, 6].)

## Constraints

1 ≤ N, Q ≤ 10^5; 1 ≤ K, A_i ≤ 10^18; 1 ≤ L_i ≤ R_i ≤ N. Subtasks: N, Q ≤ 100 (16 pts); N, Q ≤ 2000 (33 pts); full (51 pts).

## Answer

[solution.cpp](solution.cpp) — Sweep the right endpoint r. The gcds of subarrays ending at r take only O(log A_max) distinct values, constant on intervals of the left endpoint. A Fenwick tree with range add / range sum accumulates, for each left endpoint l, how many right endpoints r' so far have gcd(A[l..r']) ≤ K; a query (L, R) is then the range sum over [L, R] at time r = R. O((N log A_max + Q) log N) overall. Verified on the sample and against brute force on random arrays.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

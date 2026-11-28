# C601 — Happy Sum

Source: https://judge.hkoi.org/task/C601 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an integer K and an array A of N integers, a happy sum is a sum of some elements of A with a sign of your choice (each element used at most once). Determine whether a happy sum of K is possible, and if so exhibit coefficients C_i ∈ {−1, 0, 1} with Σ C_i A_i = K (C_i = 1: add A_i; 0: unused; −1: subtract A_i).

## Input

The first line contains two integers N and K. The second line contains N integers A_1, ..., A_N.

## Output

If no such C exists, output No. Otherwise output Yes on the first line and N integers C_1, ..., C_N on the second line. Any valid C is accepted.

## Samples

Sample 1 input:
```
3 1
2 3 10
```
Sample 1 output:
```
Yes
-1 1 0
```

Sample 2 input:
```
6 9
1 1 2 3 5 8
```
Sample 2 output:
```
Yes
-1 -1 -1 0 1 1
```

Sample 3 input:
```
4 6
1 4 8 20
```
Sample 3 output:
```
No
```

## Constraints

1 ≤ N ≤ 16; −N × 10^9 ≤ K ≤ N × 10^9; 1 ≤ A_i ≤ 10^9.

## Notes

Meet in the middle: with N ≤ 16, each half has at most 8 elements and 3^8 = 6561 sign assignments. Enumerate all signed sums of the first half into a dictionary, then for each signed sum of the second half check whether the complementary sum exists.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

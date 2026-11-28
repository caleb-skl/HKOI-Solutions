# C500 — Sliding Window Maximum

Source: https://judge.hkoi.org/task/C500 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given an array A_1, ..., A_N of length N and a parameter K. Find the maximum value of all subarrays of A with length K: max(A_i, ..., A_{i+K−1}) for all 1 ≤ i ≤ N − K + 1.

## Input

The first line contains two integers N and K. The second line contains N integers A_1, ..., A_N.

## Output

Output N − K + 1 integers: the maximum value of all subarrays of A with length K.

## Samples

Sample 1 input:
```
6 3
3 1 4 1 5 9
```
Sample 1 output:
```
4 4 5 9
```

## Constraints

1 ≤ K ≤ N ≤ 2 × 10^5; 1 ≤ A_i ≤ 10^9.

## Notes

A monotonic deque keeps the candidates for the window maximum in decreasing order; each index enters and leaves the deque once, so the whole scan is O(N).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

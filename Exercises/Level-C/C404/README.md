# C404 — Sorting Subarrays

Source: https://judge.hkoi.org/task/C404 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given a permutation P_1, ..., P_N of length N. In one operation, you may choose any subarray [l, r] with length r − l + 1 ≤ N − 1 and replace it by its sorted (non-decreasing) order. Compute the minimum number of operations needed to sort the entire permutation into 1, 2, ..., N.

## Input

The first line contains a single integer N. The second line contains N integers P_1, ..., P_N, a permutation of 1, ..., N.

## Output

Output a single integer — the minimum number of operations.

## Samples

Sample 1 input:
```
6
2 4 1 3 5 6
```
Sample 1 output:
```
1
```

Sample 2 input:
```
3
1 2 3
```
Sample 2 output:
```
0
```

## Constraints

3 ≤ N ≤ 2 × 10^5.

## Notes

Let L and R be the first and last positions with P_i ≠ i. Sorting the subarray [L, R] sorts the whole permutation, so 1 operation suffices whenever [L, R] is a proper subarray, i.e. unless both ends are misplaced. If both ends are misplaced, sorting [1, N−1] then [2, N] works whenever P_N ≠ 1, and the mirror order works whenever P_1 ≠ N; the remaining case (P_1 = N and P_N = 1) needs 3 operations, e.g. sort [2, N], then [1, N−1] after a suitable first step — and 3 always suffice. (Verified by exhaustive BFS over all permutations for N = 4 and N = 5.)

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

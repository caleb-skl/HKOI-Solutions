# C603 — Median of Two Sorted Arrays

Source: https://judge.hkoi.org/task/C603 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given two arrays A and B of length N, both sorted in non-decreasing order. Answer Q queries: given L_A, R_A, L_B, R_B, find the median among the numbers A[L_A..R_A] and B[L_B..R_B]. The median of a list of k numbers is defined as the ⌈k/2⌉-th smallest element in the list.

## Input

The first line contains two integers N and Q. The second line contains N integers (array A, sorted). The third line contains N integers (array B, sorted). Each of the next Q lines contains four integers L_A, R_A, L_B, R_B (1-indexed, inclusive).

## Output

For each query, output the median on a separate line.

## Samples

Sample 1 input:
```
4 2
1 3 5 7
2 4 6 8
2 3 2 3
1 2 3 4
```
Sample 1 output:
```
4
3
```

Sample 2 input:
```
5 3
1 1 2 3 5
1 2 4 6 8
2 4 1 3
4 5 1 3
1 4 3 5
```
Sample 2 output:
```
2
3
3
```

## Constraints

1 ≤ N ≤ 10^5, 1 ≤ Q ≤ 10^5; 1 ≤ A[i], B[i] ≤ 10^9, both arrays sorted in non-decreasing order; 1 ≤ L_A ≤ R_A ≤ N, 1 ≤ L_B ≤ R_B ≤ N.

## Notes

Each query asks for the ⌈k/2⌉-th smallest element of two sorted subarrays, found by binary-searching how many of the first m elements come from A: the split is right when everything taken is ≤ everything not taken. O(log N) per query.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

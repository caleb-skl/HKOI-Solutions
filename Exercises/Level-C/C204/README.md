# C204 — Sliding Window

Source: https://judge.hkoi.org/task/C204 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an array A containing N integers, find the maximum length of a subarray with the sum of its elements at most W. (A subarray is obtained by removing several, possibly zero or all, elements from the beginning and from the end.)

## Input

The first line contains two integers N and W. The second line contains N integers A1, ..., AN.

## Output

Output the maximum length of a subarray with the sum of elements at most W.

## Samples

Sample 1 input:
```
6 7
3 1 4 1 5 9
```
Sample 1 output:
```
3
```

Sample 2 input:
```
6 23
3 1 4 1 5 9
```
Sample 2 output:
```
6
```

Sample 3 input:
```
6 0
3 1 4 1 5 9
```
Sample 3 output:
```
0
```

## Constraints

1 ≤ N ≤ 10^5, 0 ≤ W ≤ 10^9; 0 ≤ Ai ≤ 10^4.

## Notes

Because every Ai ≥ 0, a two-pointer sliding window works: the left end only moves forward. (The worked example in the statement uses W = 6 while Sample 1 uses the same array with W = 7; both are as shown on the page.)

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

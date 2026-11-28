# C701 — Merging sub-arrays

Source: https://judge.hkoi.org/task/C701 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Perform a given sequence of M merge steps on an array a. In each step, two adjacent sorted sub-arrays a[l1..r1] and a[l2..r2] (with r1 + 1 = l2) are merged into a sorted sub-array a[l1..r2]. The steps are guaranteed to be such that the two sub-arrays are already sorted at each step, and the array can be fully sorted if all merges are done correctly. After each step, output the merged sub-array.

## Input

The first line contains two integers N and M, the size of the array and the number of steps. The second line contains N integers. Each of the next M lines contains four integers l1, r1, l2, r2 (1-indexed, r1 + 1 = l2).

## Output

After each step, output the sub-array a[l1..r2] on its own line.

## Samples

Sample 1 input:
```
6 5
4 7 1 8 2 5
1 1 2 2
1 2 3 3
4 4 5 5
4 5 6 6
1 3 4 6
```
Sample 1 output:
```
4 7
1 4 7
2 8
2 5 8
1 2 4 5 7 8
```

Sample 2 input:
```
2 1
5 4
1 1 2 2
```
Sample 2 output:
```
4 5
```

Sample 3 input:
```
4 3
0 0 0 0
1 1 2 2
3 3 4 4
1 2 3 4
```
Sample 3 output:
```
0 0
0 0
0 0 0 0
```

## Constraints

2 ≤ N ≤ 100, 1 ≤ M ≤ 1000; −2147483648 ≤ a_i ≤ 2147483647.

## Notes

The judge rotated this task's statement between loads on 28 Nov 2026; an earlier variant is noted at the end of the Notes. The version archived here is the one that repeated on consecutive loads. The earlier variant allowed N, Q up to 10^5 with arbitrary (possibly overlapping) sorted sub-arrays; the samples were identical.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

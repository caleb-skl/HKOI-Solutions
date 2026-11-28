# C700 — Merging arrays

Source: https://judge.hkoi.org/task/C700 · Time limit: 3.000 s · Memory limit: 256 MB

## Problem

Given two non-decreasing arrays a and b of sizes N and M, merge them into one non-decreasing array c of size N + M. (The page asks for a genuine merge, not appending one array to the other and sorting.)

## Input

The first line contains two integers N and M. The second line contains N integers (array a, sorted in non-decreasing order). The third line contains M integers (array b, sorted in non-decreasing order).

## Output

Output the merged array in one line: the N + M integers separated by spaces, in ascending order.

## Samples

Sample 1 input:
```
4 5
2 4 6 8
1 3 5 7 9
```
Sample 1 output:
```
1 2 3 4 5 6 7 8 9
```

Sample 2 input:
```
5 3
-4 -2 1 2 8
-10 -2 -2
```
Sample 2 output:
```
-10 -4 -2 -2 -2 1 2 8
```

## Constraints

1 ≤ N, M ≤ 100,000; −2147483648 ≤ a_i, b_i ≤ 2147483647.

## Notes

Two pointers walk both arrays once — O(N + M). The judge rotated this task's statement between loads on 28 Nov 2026; an earlier variant is noted at the end of the Notes. The version archived here is the one that repeated on consecutive loads. The earlier variant had a 1.000 s limit and values in [−10^9, 10^9]; the samples were identical.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

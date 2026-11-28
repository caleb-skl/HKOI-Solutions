# D803 — Insertion sort

Source: https://judge.hkoi.org/task/D803 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Insertion sort builds the sorted array one item at a time: for i = 1 to N − 1, take A[i] and swap it leftwards while it is smaller than its left neighbour (while j > 0 and A[j] < A[j − 1]: swap, j = j − 1). Sort in ascending order, and after each iteration output the sorted prefix built so far — as the samples show, the line for element i (counting the first element as iteration 1) contains the first i elements in sorted order.

## Input

Line 1: N. Line 2: N integers.

## Output

Output N lines: line i contains the first i elements after inserting the i-th element, separated by spaces.

## Constraints

- 1 ≤ N ≤ 100
- -10^9 ≤ A_i ≤ 10^9

## Samples

### Sample 1

Input:
```
5
7 2 -3 0 1
```

Output:
```
7
2 7
-3 2 7
-3 0 2 7
-3 0 1 2 7
```

### Sample 2

Input:
```
3
5 5 5
```

Output:
```
5
5 5
5 5 5
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

# E4517 — Sum of a Column

Source: https://judge.hkoi.org/task/E4517 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an H × W numeric grid and a 1-based column index C, compute the sum of all the values in column C.

## Input

Line 1: H and W. Then H lines, each with W space-separated integers. Last line: C, the 1-based column index.

## Output

Output a single integer: the sum of all values in column C.

## Constraints

- 1 ≤ H, W ≤ 10
- Each grid value is between -10^9 and 10^9
- 1 ≤ C ≤ W

## Samples

### Sample 1

Input:
```
3 4
1 2 3 4
-5 0 7 8
9 -10 11 12
2
```

Output:
```
-8
```

### Sample 2

Input:
```
1 1
-1000000
1
```

Output:
```
-1000000
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

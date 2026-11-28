# E4516 — Sum of a Row

Source: https://judge.hkoi.org/task/E4516 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an H × W numeric grid and a 1-based row index R, compute the sum of all the values in row R.

## Input

Line 1: H and W. Then H lines, each with W space-separated integers. Last line: R, the 1-based row index.

## Output

Output a single integer: the sum of all values in row R.

## Constraints

- 1 ≤ H, W ≤ 10
- Each grid value is between -10^9 and 10^9
- 1 ≤ R ≤ H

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
10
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

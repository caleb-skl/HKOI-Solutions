# E4611 — Horizontal Grid Mirror

Source: https://judge.hkoi.org/task/E4611 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a grid of h rows and w columns (0-based indices), print it after mirroring horizontally: in the mirrored grid, the value at row r, column c is grid[r][w−1−c] — each row is reversed.

## Input

Line 1: h and w. Then h lines, each with w integers.

## Output

Print h lines, each with w integers separated by a single space.

## Constraints

- 1 ≤ h, w ≤ 100
- -1,000 ≤ each grid value ≤ 1,000

## Samples

### Sample 1

Input:
```
2 3
1 2 3
4 5 6
```

Output:
```
3 2 1
6 5 4
```

### Sample 2

Input:
```
3 1
7
8
9
```

Output:
```
7
8
9
```

### Sample 3

Input:
```
1 4
10 20 30 40
```

Output:
```
40 30 20 10
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

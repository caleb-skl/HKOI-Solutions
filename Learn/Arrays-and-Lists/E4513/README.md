# E4513 — Traverse a Numeric Grid

Source: https://judge.hkoi.org/task/E4513 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Store an H × W numeric grid and visit each cell in row-major order (row 0 left to right, then row 1, and so on), printing the values encountered — i.e. print the grid row by row.

## Input

Line 1: H and W. Then H lines, each with W space-separated integers.

## Output

Print H lines, each with W space-separated integers.

## Constraints

- 1 ≤ H, W ≤ 10
- Each grid value is between -10^9 and 10^9

## Samples

### Sample 1

Input:
```
2 3
10 20 30
40 50 60
```

Output:
```
10 20 30
40 50 60
```

### Sample 2

Input:
```
3 2
1 2
3 4
5 6
```

Output:
```
1 2
3 4
5 6
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

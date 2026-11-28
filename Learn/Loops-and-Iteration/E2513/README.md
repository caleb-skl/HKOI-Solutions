# E2513 — Coordinates Column by Column

Source: https://judge.hkoi.org/task/E2513 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Print every cell of a grid with H rows and W columns in column-major order: finish each column (top to bottom) before moving to the next. Rows and columns are 0-based.

## Input

One line with two integers H and W, separated by one space.

## Output

One line per cell, in column-major order: row number and column number separated by one space.

## Constraints

- 1 ≤ H ≤ 10
- 1 ≤ W ≤ 10

## Samples

### Sample 1

Input:
```
3 4
```

Output:
```
0 0
1 0
2 0
0 1
1 1
2 1
0 2
1 2
2 2
0 3
1 3
2 3
```

### Sample 2

Input:
```
2 3
```

Output:
```
0 0
1 0
0 1
1 1
0 2
1 2
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

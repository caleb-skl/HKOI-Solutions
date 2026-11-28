# E4514 — Cell at Row and Column

Source: https://judge.hkoi.org/task/E4514 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an H × W numeric grid and a 1-based row R and column C, output the value stored in that cell (grid[R−1][C−1] in 0-based storage).

## Input

Line 1: H and W. Then H lines, each with W space-separated integers. Last line: R and C, the 1-based row and column of the requested cell.

## Output

Output the value stored at row R, column C as a single integer.

## Constraints

- 1 ≤ H, W ≤ 10
- Each grid value is between -10^9 and 10^9
- 1 ≤ R ≤ H
- 1 ≤ C ≤ W

## Samples

### Sample 1

Input:
```
3 2
5 8
-3 0
2 1
2 2
```

Output:
```
0
```

### Sample 2

Input:
```
2 2
-5 8
0 14
1 1
```

Output:
```
-5
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

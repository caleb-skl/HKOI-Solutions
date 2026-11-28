# E4613 — Valid Orthogonal Neighbours

Source: https://judge.hkoi.org/task/E4613 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a grid and a 0-based position (row, col), print the sum of the values of all valid orthogonal neighbours of that cell (above, below, left, right) — neighbours outside the grid do not exist and contribute nothing. (Note: the starter snippet shown on the page reads grid[row−1][col] unconditionally, which is wrong for row = 0; the archived program guards all four directions.)

## Input

Line 1: h and w. Then h lines, each with w integers. Last line: row and col, the 0-based position of the target cell.

## Output

Print a single integer: the sum of the values of all valid orthogonal neighbours.

## Constraints

- 1 ≤ h, w ≤ 100
- -1,000 ≤ each grid value ≤ 1,000
- 0 ≤ row < h
- 0 ≤ col < w

## Samples

### Sample 1

Input:
```
3 3
1 2 3
4 5 6
7 8 9
1 1
```

Output:
```
20
```

### Sample 2

Input:
```
2 2
10 20
30 40
0 0
```

Output:
```
50
```

### Sample 3

Input:
```
1 1
42
0 0
```

Output:
```
0
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

# C801 — Flood Fill

Source: https://judge.hkoi.org/task/C801 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a grid of N rows and M columns of empty cells ('.') and blocked cells ('X'), and a starting empty cell (x, y), fill every cell in the same region (4-connected through empty cells) with the character 'O'.

## Input

The first line contains two integers N and M. The next N lines contain M characters each, describing the grid ('.' empty, 'X' blocked). The last line contains two integers x and y, the coordinates of the starting cell (1-indexed: x is the row, y is the column).

## Output

Output N lines of M characters each: the grid after the flood fill.

## Samples

Sample 1 input:
```
5 5
..X..
.X.X.
X...X
.X.X.
..X..
3 3
```
Sample 1 output:
```
..X..
.XOX.
XOOOX
.XOX.
..X..
```

Sample 2 input:
```
3 4
....
....
....
1 1
```
Sample 2 output:
```
OOOO
OOOO
OOOO
```

## Constraints

1 ≤ N, M ≤ 100; 1 ≤ x ≤ N, 1 ≤ y ≤ M; the starting cell is empty.

## Notes

The page's Input section calls N and M "the number of vertices and edges" — a copy-paste slip; they are the numbers of rows and columns, as the rest of the page makes clear.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

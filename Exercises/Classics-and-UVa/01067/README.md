# 01067 — Maze

Source: https://judge.hkoi.org/task/01067 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

The maze can be looked upon as an N × N grid with some lines omitted. The line pattern of every cell of the grid can be represented by a hexadecimal number: the value is the sum of the values of the walls present, where the top wall = 8, the left wall = 1, the bottom wall = 2 and the right wall = 4. For example, the 6 × 6 maze of Figure 1 on the judge page is represented as:

```
CFDF9E
3C186D
D575F5
34F384
F3CF53
FF3A6F
```

You are given a maze. The entrance is at the left top corner of the maze. There is only one exit in the maze, and the exit cell is not the same as the entrance cell. Write a program to find the way from the entrance to the exit of the maze. When there is more than one path from the entrance to the exit, you must output any one of the shortest paths.

## Input

The first line of the input contains a positive integer N (2 ≤ N ≤ 10), which is the size of the maze. The next N lines each contains N hexadecimal numbers (0-9, A-F) describing the maze.

## Output

The judge page has no Output section; as shown by its worked example, output N lines of N characters: '*' for each cell on the path and '.' for every other cell.

## Samples

Sample 1 input:
```
6
CFDF9E
3C186D
D575F5
34F384
F3CF53
FF3A6F
```
Sample 1 output:
```
*.....
**....
.*....
.*..**
.**.**
..***.
```

## Constraints

2 ≤ N ≤ 10.

## Notes

The entrance is the opening on the left side of the top-left cell; the exit is the one other opening on the boundary of the grid (in the sample, the right side of the cell in row 5, column 6). A step between two cells is possible exactly when the shared side is open on both cells. The archived program finds the exit opening, then a shortest path from the top-left cell to the exit cell by breadth-first search.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

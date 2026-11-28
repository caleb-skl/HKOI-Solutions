# B201 — Multisource BFS

Source: https://judge.hkoi.org/task/B201 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a grid of N rows and M columns and K source cells, the distance of a cell is the minimum number of moves (up, down, left or right, staying inside the grid) needed to travel from the cell to a source cell. Find the distance of every cell to the nearest source.

## Input

The first line contains two integers N and M. The second line contains an integer K. Each of the next K lines contains two integers x_i and y_i, the row and column of a source cell. All source cells are distinct.

## Output

Output N lines, each containing M integers separated by a space: the distance of each cell to the nearest source cell.

## Samples

Sample 1 input:
```
3 4
2
1 2
3 4
```
Sample 1 output:
```
1 0 1 2
2 1 2 1
3 2 1 0
```

Sample 2 input:
```
5 5
2
2 2
2 3
```
Sample 2 output:
```
2 1 1 2 3
1 0 0 1 2
2 1 1 2 3
3 2 2 3 4
4 3 3 4 5
```

## Constraints

1 ≤ N, M ≤ 10^3; 1 ≤ K ≤ N × M; 1 ≤ x_i ≤ N, 1 ≤ y_i ≤ M.

## Notes

All sources enter the queue at distance 0 before the search starts, so the first time a cell is reached is via a nearest source (there are no obstacles, so the result equals the Manhattan distance to the closest source).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

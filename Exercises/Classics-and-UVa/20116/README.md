# 20116 — Unidirectional TSP

Source: https://judge.hkoi.org/task/20116 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

The problem is to find the shortest path through a rectangular grid of numbers. The grid has m rows and n columns. The path starts in column 1, and ends in column n. The path can start in any row, and can end in any row. At each step, the path moves one column to the right, and can move to the row above, the row below, or stay in the same row. The rows are considered to wrap around, so that the row above row 1 is row m, and the row below row m is row 1. The cost of a path is the sum of the numbers in the cells visited. The path must visit exactly one cell in each column. Find the path of minimum cost. If there are multiple paths of minimum cost, find the lexicographically smallest path, where the path is represented as a sequence of row numbers, one for each column, in order.

For example, the minimum cost path for the matrix in Sample 1 is 1 2 3 4 4 5, with cost 16. Note that the path 1 2 3 4 5 5 has the same cost but is lexicographically larger.

## Input

The input consists of matrix specifications. The first line contains two integers m and n, the number of rows and columns. The next m lines contain n integers each, the numbers in the matrix. The input is terminated by end of file.

## Output

For each matrix, output the lexicographically smallest minimum cost path as a sequence of row numbers, one for each column, in order, separated by a single space. On the next line, output the cost of the path.

## Samples

Sample 1 input:
```
5 6
3 4 1 2 8 6
6 1 8 2 7 4
5 9 3 9 9 5
8 4 1 3 2 6
3 7 2 8 6 4
```
Sample 1 output:
```
1 2 3 4 4 5
16
```

Sample 2 input:
```
2 2
9 10
9 10
```
Sample 2 output:
```
1 1
19
```

## Constraints

1 < m < 10, 1 < n < 100, −30 ≤ the numbers in the matrix ≤ 30.

## Notes

This is the classic ACM problem "Unidirectional TSP" (UVa 116). The archived program computes, for every cell, the minimum cost of completing the path from that cell to the last column (dynamic programming from right to left, with wrap-around rows), then walks from the first column always choosing the smallest row that still admits an optimal completion, which yields the lexicographically smallest minimum-cost path. Footer on the page: "Copyright ACM. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

# 01056 — Counting Rectangles

Source: https://judge.hkoi.org/task/01056 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a rectangular grid of size N × M. Some cells are "empty", while other cells are "filled". You need to count how many rectangles there are such that all cells in the rectangles are filled. Note that the four sides of a rectangle must be parallel to the sides of the grid. If a cell is filled, we will denote it with 1, otherwise 0.

For example, if the grid is:
```
11
01
```
Then the answer is 5.

## Input

The first line consists of two integers N and M, where N is the number of rows of the grid and M is the number of columns of the grid. The next N lines each contain M characters of "0" and "1" (without spaces in between). The i-th line represents the i-th row of the grid.

## Output

Output the number of rectangles.

## Samples

Sample 1 input:
```
2 2
11
01
```
Sample 1 output:
```
5
```

Sample 2 input:
```
4 3
110
101
111
011
```
Sample 2 output:
```
22
```

## Constraints

N, M ≤ 1000.

## Notes

1×1 rectangles count (a single filled cell is a rectangle). The diagrams illustrating the five rectangles of the example are garbled on the judge page, but both sample counts were verified by direct enumeration. The archived program counts, for each row as the bottom side, the all-ones subrectangles ending at that row using column heights and a monotone stack, in O(N·M) time.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

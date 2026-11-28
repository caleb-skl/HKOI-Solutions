# C201 — 2D Partial Sum

Source: https://judge.hkoi.org/task/C201 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Imagine a city with a rectangular grid of size N × M. The number of people living in the cell on the i-th row and j-th column is Ai,j. Process Q queries of the form (R1, C1, R2, C2), where (R1, C1) and (R2, C2) are the top-left and bottom-right corner cells of a rectangle, and find the sum of Ai,j over the rectangle. (The page notes that exercise C200 should be completed first.)

## Input

The first line contains three integers N, M and Q. The next N lines contain M integers each. The following Q lines each contain four integers R1, C1, R2, C2.

## Output

For each query, output a single integer on a new line: the sum of the integers in the queried rectangle.

## Samples

Sample 1 input:
```
2 3 3
3 1 4
1 5 9
1 2 1 3
1 2 2 3
2 2 2 3
```
Sample 1 output:
```
5
19
14
```

Sample 2 input:
```
1 1 1
8
1 1 1 1
```
Sample 2 output:
```
8
```

Sample 3 input:
```
3 4 5
3 1 4 1
5 9 2 6
5 3 5 8
1 3 1 4
1 1 1 1
1 1 2 2
2 2 3 4
2 3 3 4
```
Sample 3 output:
```
5
3
18
33
21
```

## Constraints

1 ≤ N, M ≤ 500, 1 ≤ Q ≤ 2 × 10^5; 1 ≤ Ai,j ≤ 1000; 1 ≤ R1 ≤ R2 ≤ N, 1 ≤ C1 ≤ C2 ≤ M.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

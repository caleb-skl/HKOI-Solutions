# NP1403 螺旋矩陣 (Spiral Matrix)

Source: CSP-JS-and-NOIP group, NP1403. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1403 — file I/O: `matrix.in` / `matrix.out`. Limits: 1 s, 128 MB.

## Problem

An $n \times n$ matrix is filled with $1, 2, \dots, n^2$ in a clockwise spiral starting at the top-left corner and initially moving right, turning right whenever the cell ahead is outside the matrix or already filled. Given $n \le 30000$ and a cell $(i, j)$, output the number in that cell.

Sample: for $n = 4$ the matrix is
```
1  2  3  4
12 13 14 5
11 16 15 6
10 9  8  7
```
so $(2, 3)$ holds 14.

## Answer

Layer arithmetic in $O(1)$. The cell lies on layer $k = \min(i, j, n - i + 1, n - j + 1)$; the layers outside it contain $n^2 - s^2$ cells where $s = n - 2k + 2$ is the side of the layer's square, so the layer starts at its top-left corner $(k, k)$ with value $n^2 - s^2 + 1$. The offset along the layer follows whichever of its four sides the cell is on: top row left-to-right, right column top-to-bottom, bottom row right-to-left, left column bottom-to-top.

Verification: the sample reproduces; every cell of every spiral with $n \le 10$ matched a direct simulation of the walk.

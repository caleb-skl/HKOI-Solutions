# PC2313 Infinite Fields

Source: CityU-HKSC group, PC2313. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2313 — standard I/O. Limits: 1 s, 256 MB.

## Problem

An $N \times M$ grid $A$ ($N, M \le 1500$) is tiled infinitely in both directions to form a plane $P$. Given one rectangle (rows $x_1..x_2$, columns $y_1..y_2$, coordinates up to $10^9$), output its sum in $P$ modulo $1{,}000{,}000{,}007$.

Sample: $A = [[1,2,3],[4,5,6]]$, rectangle rows 2–5, columns 3–4 → 28.

## Answer

With $S$ the 2D prefix sums of $A$ (modulo the prime), define $F(X, Y)$ as the sum over rows $1..X$, columns $1..Y$ of $P$. Writing $X = q_x N + r_x$ and $Y = q_y M + r_y$ decomposes the region into full tiles, full-row strips, full-column strips and a corner:
$F = q_x q_y S(N, M) + q_x S(N, r_y) + q_y S(r_x, M) + S(r_x, r_y)$,
computed with `__int128` products. The answer is the inclusion–exclusion $F(x_2, y_2) - F(x_1 - 1, y_2) - F(x_2, y_1 - 1) + F(x_1 - 1, y_1 - 1)$.

Verification: the sample reproduces; 40 random small grids and rectangles match direct cell-by-cell summation over the tiling.

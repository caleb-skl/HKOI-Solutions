# NP1623 憤怒的小鳥 (Angry Birds)

Source: CSP-JS-and-NOIP group, NP1623. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1623 — file I/O: `angrybirds.in` / `angrybirds.out`. Limits: 2 s, 512 MB.

## Problem

Each of $T$ levels has $n \le 18$ pigs at distinct coordinates $(x_i, y_i)$ with $0 < x_i, y_i < 10$, given to two decimal places. One bird flies along a parabola $y = ax^2 + bx$ with $a < 0$ (chosen freely per bird) and kills every pig on its trajectory. Find the minimum number of birds that kills all pigs. (The input's $m \in \{0, 1, 2\}$ records structural guarantees the original editorial used for a pruned search; the solution below does not need them.)

Samples: two levels solvable with 1 bird each; three levels needing 2, 2, 3; one level of 10 pigs needing 6.

## Answer

Work in exact integer arithmetic: scale the coordinates to hundredths $X, Y$. For a pair of pigs $i, j$ with $X_i \ne X_j$, the parabola through them has $a = 100\,(Y_i X_j - Y_j X_i) / (X_i X_j (X_i - X_j))$, so $a < 0$ is an exact sign test, and pig $k$ lies on the same parabola iff the integer determinant of the rows $(X^2, X, 100Y)$ over $i, j, k$ is zero. Collect the kill-mask of every valid pair (plus every singleton mask), then run a set-cover DP over the $2^n$ masks, always covering the lowest set bit first. (The judge's text extraction truncates two of the samples; the values used here are the rendered ones.)

Verification: all samples reproduce; 150 random small levels matched an independent exact-rational (fractions) brute force over all pair parabolas.

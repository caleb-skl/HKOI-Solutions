# PC2423 Minimum Perimeter Photo

Source: CityU-HKSC group, PC2423. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2423 — standard I/O. Limits: 1 s, 256 MB.

## Problem

$N \le 2 \times 10^5$ aircraft start at even coordinates $(X_i, Y_i)$ with $|X_i|, |Y_i| \le 10^9$, each moving at speed 1 in a cardinal direction forever. At any integer time $t \ge 0$ a photo (an axis-aligned rectangle containing all aircraft) can be taken; find the minimum possible perimeter $2 \times ((\max x - \min x) + (\max y - \min y))$.

Sample: five aircraft give 8, attained at $t = 2$.

## Answer

Let $f(t) = W_x(t) + W_y(t)$, the sum of the $x$- and $y$-extents. Each extent is a maximum of lines minus a minimum of lines, hence convex in $t$; so $f$ is convex and its integer differences $f(t+1) - f(t)$ are non-decreasing. Binary-search the first $t \ge 0$ with $f(t+1) - f(t) \ge 0$ and output $2 f(t)$. All breakpoints satisfy $|t| \le 2 \times 10^9$ (coordinate differences over speed differences of at least 1) and the eventual slope is non-negative, so searching $[0, 2 \times 10^9 + 2]$ is safe; each $f$ evaluation is $O(N)$.

Verification: the sample reproduces; 40 random small instances match exhaustive evaluation over $t \in [0, 200]$.

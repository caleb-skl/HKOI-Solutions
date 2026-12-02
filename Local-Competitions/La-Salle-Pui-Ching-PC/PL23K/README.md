# PL23K Keep Them Stacked

Source: La-Salle-Pui-Ching-PC group, PL23K. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL23K — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

Three rectangular papers with heights $H_i$ and widths $W_i$ ($1 \le H_i, W_i \le 100$) may be placed anywhere in the plane, without rotation, overlapping freely. Print the smallest possible area of their union.

Sample: `1 5 3 2 5 4` → `21`.

## Answer

Fix the first rectangle at the origin. The union area is piecewise linear in each of the other rectangles' offsets, with breakpoints only where an edge of one rectangle aligns with an edge of another; hence some optimal placement has every offset at such an alignment. For rectangle $b$ relative to rectangle $a$ the candidate offsets are $\{-W_b,\ 0,\ W_a - W_b,\ W_a\}$ (and the same with $H$ vertically). Taking rectangle 1's candidates relative to rectangle 0, plus candidates routed through rectangle 2 (alignments with 0 composed with alignments between 1 and 2, in both directions), gives at most 20 candidate offsets per axis per rectangle — a few thousand placements in total. Each placement's union area is evaluated exactly by inclusion–exclusion (sum of areas − pairwise overlaps + triple overlap) in integer arithmetic, and the minimum is printed. Integer offsets suffice because all dimensions are integers and breakpoints are at integer alignments.

Verification: the sample reproduces (21: the $3\times2$ hides inside the $5\times4$, and the $1\times5$ sticks out by $1\times1$). Checked against an exhaustive search over all integer offsets in a generous box on 1,500 random small instances (all dimensions ≤ 6), 0 mismatches.

# PL17H — Hit!

Source: La Salle–Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL17H). Time limit 1.000 s, memory 256 MB. (The problem statement is © La Salle-Pui Ching Programming Challenge.) The group list title "A Very Simple Puzzle" is stale; the page title is "Hit!" and governs.

## Problem

Given N discs (1 ≤ N ≤ 10^5, centres and radii integers with |x|, |y| ≤ 10^9, 1 ≤ r ≤ 10^9), find any point lying in all of them (boundary counts), or print "No" if the intersection is empty. The judge accepts a point whose distance to each disc is within 10^-5.

## Answer

`solution.cpp` (C++20). The function f(p) = max_i (dist(p, c_i) − r_i) is convex, and the intersection is nonempty iff min f ≤ 0. Starting from the centre of the smallest disc, the solver repeatedly moves the candidate to the closest point of the currently most violated disc (its projection onto that disc): if q is any common point, the move strictly decreases dist(p, q), so the iteration homes in on the intersection. The best point seen is kept; it is output once its worst violation reaches ≤ 0, and "No" is reported after 400 iterations without reaching feasibility.

## Verification

Both samples yield valid interior points. Hundreds of random instances (including tangent and near-tangent configurations and empty intersections with small gaps) agree with a SciPy-based minimisation of the same convex function: every point output lies in all discs, and every "No" case has a certified positive minimum violation.

# J174 Crosses

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J174). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A cross is the set of lattice points on the two diagonals of an axis-parallel square of side L ≥ 1 inside the N × M grid (N, M ≤ 10⁶). Given K points (K ≤ 2×10⁵), count the crosses containing all of them.

## Answer

A point (a, b) lies on a square's main diagonal iff a − b = x − y and x ≤ a ≤ x + L; on its anti-diagonal iff a + b = x + y + L and x ≤ a ≤ x + L. Count by cases. All points on one main diagonal (shared d = a − b): for each feasible x, L ranges over an interval — summed directly. All points on one anti-diagonal (shared s = a + b): symmetric. Mixed: point 1 lies on one diagonal, which pins d (or s′ = x + y + L); every point off it must share the other invariant, giving at most two candidate (d, s′) pairs. For a candidate, L = s′ + d − 2x, so all conditions become bounds on x and the feasible x form an interval. A candidate is counted only when some point is off the main diagonal and some point is off the anti-diagonal — otherwise the square is a pure case already counted (this overlap, via a point at the square's centre, was caught by brute force during validation). K = 0 is a closed-form sum over all squares; K = 1 subtracts the squares centred on the point, which both pure cases count.

Validation: both samples reproduce, and 650 random small grids (including K = 0 and K = 1) agree with brute-force enumeration of all squares. Nothing was submitted to the judge; solutions are written and tested locally only.

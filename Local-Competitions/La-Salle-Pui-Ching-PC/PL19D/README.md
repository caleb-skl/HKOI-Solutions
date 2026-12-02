# PL19D — Drawing Circles

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL19D). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Two mutually tangent circles of radii r1 (left) and r2 rest on the ground. On each of N days, add the largest circle that touches the ground, touches exactly two existing circles and overlaps none; break ties by taking the leftmost. Output the N radii (1 ≤ r1, r2, N ≤ 3×10⁵), to within 10⁻⁶.

Samples: 9 4 4 → 1.44 0.734694 0.5625 0.444444; 10 10 1 → 2.5.

## Answer

`solution.cpp` (C++17). For ground-touching tangent neighbours, writing u = 1/√radius, the circle fitting between a and b has u = u_a + u_b. Hence every circle's u is A·u₁ + B·u₂ with non-negative integer coefficients (componentwise sums, Calkin-Wilf style), and two gap sums A·u₁ + B·u₂ can be compared exactly in 64-bit integer arithmetic: the difference reduces to comparing (ΔA)²·r2 with (ΔB)²·r1 after squaring. A priority queue holds all current gaps ordered by radius (largest first = smallest u-sum), ties broken by the left circle's centre x-coordinate; each day pops the best gap, emits 1/u², and pushes the two sub-gaps. O(N log N).

## Verification

Both samples reproduce. 60 random instances (r1, r2 ≤ 50, N ≤ 25) against a naive simulation that scans all gaps with the same exact comparisons: radius sequences agree to 10⁻⁹.

# S162 — Robos' Feast

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S162). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

The bottle at (x, y) has colour (|x| + |y|) mod 4, with tastiness T_R, T_B, T_O, T_P ≤ 100. Up to 10^4 queries (coordinates up to 10^8) each give a rectangle by opposite corners: type 1 axis-aligned, type 2 with sides at 45°. For each, output the total tastiness inside (the pattern is restored after each Robo).

## Answer

`solution.cpp` (C++20). Type 1: (|x| + |y|) mod 4 = ((|x| mod 4) + (|y| mod 4)) mod 4, and the counts of |x| mod 4 over an interval are O(1) (split at 0; on each side it is a residue class count), so the rectangle is a 4×4 convolution of two 1-D counts. Type 2: with u = x + y, v = x − y the region is an axis-aligned rectangle in (u, v), its integer points are exactly those with u ≡ v (mod 2), and |x| + |y| = max(|u|, |v|). Let Φ(M) count the rectangle's points with |u|, |v| ≤ M — an O(1) parity count over the clipped rectangle. The answer is Σ_m T_{m mod 4} (Φ(m) − Φ(m−1)); Φ's clipping pattern changes only at m ∈ {|u1|, |u2|, |v1|, |v2|}, and between consecutive critical values Φ along each residue class mod 4 is a quadratic polynomial, so class sums are evaluated by three-point interpolation and Faulhaber formulas in __int128.

## Verification

The judge sample is reproduced exactly (1, 25, 34, 15 — including Robo 3's elongated 45° rectangle, u ∈ [−1, 5], v ∈ [−1, 1]). 360 random rectangles of both types (including degenerate and negative-coordinate cases, and type-2 rectangles spanning hundreds of (u, v) values) match brute-force enumeration. 10^4 maximum-range queries run in well under a second.

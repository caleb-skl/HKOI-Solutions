# PL16K — Lattice Points

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL16K). Time limit 1.000 s, memory 64 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Given R and D (1 ≤ R ≤ 5×10⁵, 0 ≤ D ≤ 5×10⁵), count the lattice points (x, y) whose Euclidean distance from the origin differs from R by at most D: (R−D)² ≤ x² + y² ≤ (R+D)², with the lower bound dropped when R < D.

Samples: (3, 1) → 40; (2, 4) → 113; (123456, 78901) → 122406524248.

## Answer

`solution.cpp` (C++17). With F(S) = #{(x, y) : x² + y² ≤ S}, the answer is F((R+D)²) − F((R−D)² − 1) (second term omitted when R < D). F is computed by summing over x: for each x, the admissible y form 2·⌊√(S−x²)⌋ + 1 values, doubled for ±x. R+D ≤ 10⁶, so at most 10⁶ iterations with integer square roots (computed from a long-double seed with correction steps), all in 64-bit.

## Verification

All three samples reproduce, including 122406524248 exactly (the research pass could only check it against the annulus area estimate). 60 random small (R, D) against direct enumeration of the bounding square: 0 mismatches.

# PL16L — Textbook Game

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL16L). Time limit 2.000 s, memory 128 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

A textbook has N ≤ 10⁵ spreads; spread i shows F_i faces (0 ≤ F_i ≤ 10⁷). For each i, assuming Vincent opens a uniformly random spread, output his probabilities of winning (more faces than F_i), drawing (equal), and losing (fewer). Tolerance 10⁻⁶ (absolute or relative).

Samples: F = [1, 1, 3, 0] gives rows (0.25, 0.5, 0.25), (0.25, 0.5, 0.25), (0, 0.25, 0.75), (0.75, 0.25, 0); F = [2, 2, 2] gives (0, 1, 0) three times.

## Answer

`solution.cpp` (C++17). Sort a copy of F; for each i, equal_range gives the counts of smaller and equal values, greater = N − less − eq, and the three probabilities are those counts divided by N, printed to 10 decimal places.

## Verification

Both samples reproduce. 30 random arrays against direct counting: 0 mismatches.

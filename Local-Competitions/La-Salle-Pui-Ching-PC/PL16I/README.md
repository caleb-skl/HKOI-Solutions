# PL16I — RNG

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL16I). Time limit 1.000 s, memory 64 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

A generator produces X_{i+1} = (a X_i³ + b X_i² + c X_i + d) mod m with 0 ≤ a, b, c, d ≤ 1023 and 1 ≤ m ≤ 65535. A 15-term sequence over {1, 2, 3, 4} was generated, but the parameters and some terms are lost: the input is a 15-character string of digits and '?' (the first character, X_1, is always '?'). Output any valid (a, b, c, d, m, X_1) whose generated sequence stays in [1, 4] and matches every surviving term, or six −1s if none exists.

Samples: ????12341234123 → e.g. 6 4 7 5 20 1; ?222?222?222??? → e.g. 0 0 1 0 3 2; ?23411111111111 → −1 −1 −1 −1 −1 −1.

## Answer

`solution.cpp` (C++17). Only the restriction g(x) = (a x³ + b x² + c x + d) mod m for x ∈ {1, 2, 3, 4} matters: the sequence is the orbit of X_1 under g. Enumerate all 4⁴ functions g and all 4 starts (1024 candidates), simulate 15 terms, and keep the first one consistent with the pattern. Any such g is realisable with m = 5: the Vandermonde system P(x) = g(x) over F_5 (nodes 1–4, determinant 12, coprime to 5) has a unique solution, whose coefficients lie in [0, 4] ⊆ [0, 1023], and every g(x) ∈ [1, 4] is a legitimate residue mod 5. Solve it by Gauss–Jordan elimination over F_5 (keeping all entries normalised to [0, 5) — an early version skipped normalisation and negative residues broke the pivot inverses; random testing caught it). If no candidate is consistent, print the six −1s.

## Verification

Sample patterns 1 and 2 yield valid parameter sets (verified by simulation; any valid set is accepted), and sample 3 correctly yields −1s. 355 patterns — the samples, patterns derived from random real generators with terms blanked, and arbitrary patterns — were each checked two ways: the output tuple was simulated and matched against the pattern, and an independent Python enumeration of all (g, X_1) confirmed existence or non-existence: 0 failures.

# PL22B — Balanced Splitting

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL22B). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Given a binary string S of length N and Q ≤ 10⁵ queries [L, R], find for each query any sub-array of S[L..R] containing exactly half the zeros and half the ones of S[L..R], or output −1 if none exists.

## Answer

`solution.cpp` (C++17). A sub-array with exactly half the zeros and half the ones exists if and only if both counts are even: a window of length h = (R−L+1)/2 with exactly half the zeros automatically has half the ones, and as the window slides across [L, R] its zero count starts and ends symmetric around the target and changes by at most 1 per step, so it hits the target.

To find the window, anchor at zero positions: let G(j) be the number of zeros in the length-h window starting just after the j-th zero of the first half. Then G(0) = target + d and G(Z₁) = target − d, where d = (zeros in the first half) − target, and G drops by at most 1 per step. For d > 0, scanning j downward from Z₁ with jumps of size (target − G(j)) can never overshoot the target (G rises by at most 1 per step when read backwards) and must land on a j with G(j) = target; for d < 0 the interval is mirrored first. A bounded linear scan is kept as a fallback.

## Verification

The sample's five answers are all valid (special judge — answers need not match the printed ones). Existence ⟺ both counts even was verified exhaustively on all binary strings up to length 10 (94,206 queries), and the solver's outputs were validated exhaustively up to length 10 plus 300 random and adversarial (blocky, periodic) cases up to length 200 — all correct.

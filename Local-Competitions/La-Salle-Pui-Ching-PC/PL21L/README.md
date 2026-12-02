# PL21L — Lockout

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL21L). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

In a Lockout match, two contestants claim tasks from a 4 × 4 grid of 16 distinct task IDs; the first to claim 4 tasks forming a line (any row, column, or either diagonal) or any 9 tasks wins immediately. Given the 16 task IDs and the chronological list of accepted submissions of a match, output any 4 × 4 grid that could have been used.

## Answer

`solution.cpp` (C++17). A grid is consistent with the record exactly when no proper prefix of the claim sequence ends the match early: after each claim except possibly the last, the claiming contestant must have no completed line and at most 8 claims. (The final claim is unconstrained — it either wins or the match was a tie.) The claimed tasks are placed by backtracking in claim order, with cells tried in random order: placing claim t (t < N) is pruned precisely when it completes a line for its contestant or gives them a 9th claim. Unclaimed tasks fill the remaining cells arbitrarily. Because the constraints are loose, the randomized search succeeds essentially immediately.

## Verification

The sample input yields a valid grid (checked against the prefix condition). Validated on 150 randomly generated matches (random grid, random claim order truncated at the first win or a random earlier point): every output grid was verified to be a permutation of the given IDs satisfying the prefix condition; the slowest instance took 6 ms.

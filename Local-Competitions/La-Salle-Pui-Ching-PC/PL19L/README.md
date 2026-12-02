# PL19L — LRTB and TBRL

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL19L). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Fill an R×C grid (R, C ≤ 1000) with characters from a set of N (1 ≤ N ≤ 4762) so that the LRTB reading (row by row, left to right, top row first) equals the TBRL reading (column by column, top to bottom, starting from the rightmost column). Count the fillings modulo 1,000,000,007.

## Answer

`solution.cpp` (C++17). The two readings are equal iff at every position t, the cell at LRTB position t carries the same character as the cell at TBRL position t. The LRTB index of cell (r, c) (0-based) is r·C + c; the cell at TBRL position t = q·R + s is (s, C − 1 − q). Union-find over these pairings (at most 10⁶ cells) gives the number g of independent cell groups, and the answer is N^g mod 1,000,000,007 by binary exponentiation.

A caution from validation: the group count matches min(R, C) on the printed samples (3, 2, 4 and 19 groups), but it is **not** min(R, C) in general — for R = C = 2 all four cells form a single group, so the answer is N, not N². The union-find computation is cheap enough that no closed form is needed.

## Verification

All four samples reproduce (27, 4, 256, 300916151). Brute-force enumeration of all fillings for small cases — (N, R, C) ∈ {(2,1,1), (2,1,4), (2,2,2), (2,2,3), (2,3,2), (2,3,3), (3,2,2), (2,4,1), (3,1,5), (2,4,3)} — matches in every case, including (2,2,2) → 2 confirming the single-group behaviour above.

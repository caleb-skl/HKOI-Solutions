# PL18G — Go

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL18G). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

On a 19×19 Go board, place exactly N white stones and M black stones (1 ≤ N, M ≤ 80), using all of them, so that every black stone has all four orthogonal neighbours occupied (by black or white stones) and every white stone is orthogonally adjacent to at least one black stone. Output any valid grid ('o' white, 'x' black, '.' empty), or "Impossible".

Samples: (20, 25) — a 5×5 black block ringed by white; (21, 10) — two surrounded clusters; (5, 2) — Impossible.

## Answer

`solution.cpp` (C++17). The white set is forced: every neighbour cell of a black stone must be occupied, and a white stone must touch a black stone, so the whites are exactly the vertex boundary ∂B of the black set B. Black stones cannot sit on the board edge (they need four neighbours). The problem is therefore purely: **find M interior cells whose vertex boundary has size exactly N.**

Feasibility: N ≤ 4M is necessary (each black contributes at most 4 boundary cells), and N ≥ BMIN[M], the minimum vertex boundary of an M-cell set. The BMIN table in the code was computed offline: the constructor below achieves every table value, integer programming (HiGHS) confirms the values are minimal for M ≤ 18 (4, 6, 7, 8, 8, 9, 10, 10, 11, 11, 12, 12, 12, 13, 13, 14, 14, 14 — e.g. the L-tromino gives 7 for M = 3 and the plus pentomino gives 8 for M = 5), and an exhaustive run of the constructor over all 5,400 pairs (N, M) with N ≤ min(80, 4M) succeeded **iff** BMIN[M] ≤ N — no gaps in between.

Construction: greedy growth from the centre, always adding the cell whose boundary change best matches the average change still needed, followed by exact local repair (single relocations evaluated exactly), with seeded hill-climbing restarts as a fallback. The final grid is emitted only after its boundary is verified to equal N.

## Verification

Both feasible samples are produced (checked by an independent validator: exact stone counts, every black fully surrounded, every white touching a black), and (5, 2) yields Impossible since BMIN[2] = 6 > 5. The exhaustive 5,400-pair sweep above, plus a 474-pair boundary-focused sweep of the shipped binary, all agree with the interval rule BMIN[M] ≤ N ≤ 4M.

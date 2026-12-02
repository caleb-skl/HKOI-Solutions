# PL16A — Shuttle Bus

Source: La Salle–Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL16A). Time limit 2.000 s, memory 256 MB. (The problem statement is © La Salle-Pui Ching Programming Challenge.) The group list title "A Number of Factors" is stale; the page title is "Shuttle Bus" and governs.

## Problem

On a 2 × N board (1 ≤ N ≤ 10^9), some cells are churches (blocked); the office (1,1) is never blocked. The bus starts at (1,1), moves up/down/left/right, and must visit every free cell exactly once, ending anywhere. Decide whether such a Hamiltonian path exists. Church positions are read as M lines (duplicates are not excluded by the statement and are deduplicated).

## Answer

`solution.cpp` (C++20): a column-scan plug DP. The frontier state is the pair of segment labels on the next column's cells — **S** (the segment whose other end is the start), **F** (the segment whose other end is the unique finished endpoint), **X** (a detached segment, necessarily with both ends on the frontier) — plus flags for "the finished endpoint exists" and "the path is complete". Each column transition enumerates the vertical edge and the two outgoing edges, joins the pieces with a union-find, and checks every resulting segment's ends accounting: live ends + permanent ends = 2 − (far ends behind S/F plugs), with at most one finished endpoint overall and no disjoint closed loop or second path. Blocked columns are sparse, so long runs of empty columns are applied by binary exponentiation of the transition function over the ~32 states.

## Verification

All three samples reproduced. The DP agrees with exhaustive Hamiltonian-path search on **all 682 boards with N ≤ 5** and on 300 random boards with N ∈ {6, 7}. Sanity checks at N = 10^9 (empty board → Yes; a single church at (2, 500000000) → No by the colour count) run instantly.

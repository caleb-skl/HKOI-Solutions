# S234 — Triangle Tour

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S234). Time limit 2.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Triangular grid with N layers (2 ≤ N ≤ 1000): row r (1-indexed from the top) has r vertices (r, 1..r). Edges join (r, c)–(r, c+1) within a row, and (r, c)–(r+1, c) and (r, c)–(r+1, c+1) between consecutive rows. K vertices are traps and cannot be visited; trap rows are pairwise at least 3 apart (X_i ≥ X_{i−1} + 3), so K ≤ ⌈N/3⌉. Output a Hamiltonian path that visits every non-trap vertex exactly once (any start; a solution is guaranteed to exist).

Samples: N=3 with trap (3,2) → a 5-vertex path; N=5 with traps (2,2), (5,3) → a 13-vertex path. Both reproduced exactly by the solver (paths differ from the sample but are valid).

## Answer

`solution.cpp` (C++20). The triangle is decomposed into horizontal bands of 3 rows (band heights tried in the order 3, 6; remainders 4 and 5 use {4, 3} and {5, 3}). A recursive builder walks the bands top to bottom: each band is solved as a Hamiltonian path that starts at a down-neighbour of the previous band's last cell (at most 2 candidates) and, except for the last band, ends anywhere on the band's bottom row — the end cell then fixes the next band's entry. Failed (band start row, previous end) states are memoised so the backtracking never retries a dead state.

Each band is solved by DFS with Warnsdorff ordering (fewest onward moves first), incremental degree maintenance, degree pruning (a degree-0 unvisited cell can only be the final cell; degree-1 cells not adjacent to the head are forced final cells, at most one), a local cut test at the previous head (bounded BFS), and an exact connectivity check (full BFS) every 256 nodes.

## Verification

- Both judge samples produce valid paths (cell set and adjacency checked independently).
- Exhaustive validation: **every** legal trap configuration for N ≤ 11 — 12,969 configurations, 0 failures.
- Large random instances at N=100, 500 and 1000 mostly pass; the hardest solved case (N=1000, 231 traps, Python seed 9) outputs all 500,269 cells.

## Known limitations (honest)

- **Speed:** the hardest N=1000 case takes ~10 s on a 1.5-CPU VM — well over the 2 s judge limit. The per-node connectivity checks dominate.
- **Incompleteness at scale:** the band search can exhaust its budget on some trap combinations at large N and output nothing. Smallest known failing example: N=97 with traps (85, 26), (88, 53), (91, 49) — three traps exactly 3 rows apart in the bottom quarter. Raising the node/attempt caps by 50× does not fix it within 55 s, so this is a search-structure problem, not just a budget problem. All configurations up to N=11 and the large majority of random large instances are solved; a profile-DP (plug DP) over 3-row strips would be the principled fix and is left as future work.

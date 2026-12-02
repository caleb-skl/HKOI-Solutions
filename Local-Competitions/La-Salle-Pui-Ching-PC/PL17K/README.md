# PL17K — Knights

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL17K). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

On an N × M grid (N, M ≤ 100), K cells already hold knights. In phase 2, repeatedly, whenever two knights share a row or a column, every empty cell between them is immediately filled, until nothing more can be filled. Knights never move. Add as few extra knights as possible in phase 1 so that after phase 2 the whole grid is occupied; output that minimum number.

Samples: (N, M, K) = (1, 1, 0) → 1; (2, 2, 0) → 4; 3×3 with every cell but the centre occupied → 0.

## Answer

`solution.cpp` (C++17). **The closure fills the whole grid if and only if the starting set contains all four corner cells** (with "corners" read as the set of distinct corner cells on degenerate grids).

- Necessity: a corner cell is never strictly between two cells of its row or its column, so the phase-2 rule can never create it — each missing corner must be added by hand.
- Sufficiency: with all four corners present, rows 1 and N and columns 1 and M fill completely; then every row contains knights in columns 1 and M, so every row fills too.

Hence the answer is simply the number of corner cells not already occupied.

## Verification

All three samples reproduce. Exhaustive check against subset search with a direct closure simulation: every starting subset on grids 1×1, 1×2, 1×4, 2×1, 4×1, 2×2, 2×3, 3×2, 3×3, plus 150 random 4×4 subsets (848 instances): 0 mismatches.

# M2502 Twin Dance

Source: [HKOI Online Judge — M2502](https://judge.hkoi.org/task/M2502) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

N dancers (3 ≤ N ≤ 300) with distinct heights stand in a row; "dancer j" always means whoever currently stands at position j. Two sorting dances are defined by pseudocode: Bubble Sort (for i, for j: if position j's dancer is taller than position j+1's, they swap) and Selection Sort (for i, for j > i: if position i's dancer is taller than position j's, they swap immediately). Given the chronological list of M swaps (as position pairs) produced by one of the two dances on an unknown initial arrangement, print `bubble` if it must be Bubble Sort, `selection` if it must be Selection Sort, or `uncertain` if both are possible (all lowercase; case-sensitive).

## Answer

[solution.cpp](solution.cpp). Both algorithms compare fixed position pairs in a fixed order, and the dancers at those positions are determined by the swaps so far. Walk the comparison list: if the next recorded dance equals this comparison it was a swap (left dancer taller), otherwise a non-swap (left dancer shorter). Feasibility is whether the resulting strict inequalities between dancers are acyclic (Kahn's algorithm). Sample 1's order (3,4) (4,5) (3,4) (2,3) (1,2) is genuinely Bubble — the swaps fall in passes 1, 1, 2, 3, 4. Verified exhaustively: every dance sequence of every permutation for N = 3..7 is classified correctly.

Note: this page also rotated (see the archive research notes). An earlier variant was a different problem about skill levels a_i (single integer output; samples 3 1 4 1 5 → 4 and 9 8 5 3 4 7 → 18); its description as extracted did not match its own samples and it stopped appearing, so the current, self-consistent variant above is the one archived.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# PL21C — Copy of the String

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL21C). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Turn string T into string S (both length N ≤ 5·10⁵, lowercase). Two operations, usable any number of times: reorder all characters of the string for K coins, or change one character to an adjacent alphabet letter (a↔b, …, y↔z; a and z are not adjacent) for 1 coin per step. Find the minimum total cost.

## Answer

`solution.cpp` (C++17). Reordering more than once is never useful, so the answer is min(direct, K + matched), where direct = Σ|T_i − S_i| (no reorder) and matched is the optimal matching cost between the two letter multisets. For points on a line, the minimum of Σ|c − c′| over bijections between two multisets is the earth mover distance: from the letter counts, accumulate the surplus ct[c] − cs[c] across each gap between consecutive letters; the cost is the sum of the absolute accumulated surpluses. O(N + 26).

## Verification

Both samples reproduce (4 and 10). 200 random instances (N ≤ 7 over a 4-letter alphabet) against brute force over all permutations of T: 0 mismatches.

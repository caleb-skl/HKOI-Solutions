# J084 Who Moved My Cheese

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J084). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N × N cheeses of distinct weights were arranged increasing to the right and downwards, then rearranged. Using only adjacent row swaps and adjacent column swaps, output a sequence of at most 3,000,000 operations restoring the original arrangement, or "No solution".

## Answer

Row swaps move whole rows and column swaps keep every piece within its row, so throughout any sequence each piece's current row equals ρ(target row) for a single fixed permutation ρ, and its current column equals γ(target column). The arrangement is therefore restorable if and only if all pieces sharing a target row currently lie in one common row, and all pieces sharing a target column currently lie in one common column (sample 2 fails the column condition). When the conditions hold, bubble-sort the rows into place and then the columns — at most N(N−1) swaps in total.

Validation: for N = 2 the verdicts match BFS reachability over all 24 arrangements, and for N = 3 over random arrangements against a BFS of the full state space; every emitted sequence was also simulated to confirm it sorts the grid. Nothing was submitted to the judge; solutions are written and tested locally only.

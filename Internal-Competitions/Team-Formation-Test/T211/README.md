# T211 Snow Way

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T211). Standard stdin/stdout task, any valid placement accepted. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On a triangular grid (row i has cells (i, 1..i)), Alice and Bob both start at (1, 1). A type-A signpost moves Alice down (i+1, j) and Bob down-right (i+1, j+1); a type-B signpost does the opposite; an unsigned cell stops whoever reaches it. Place at most A type-A and B type-B signposts (at most one per cell, none in row N) so Alice ends at (N, X) and Bob at (N, Y), X ≤ Y, or report impossibility. N ≤ 10^5; A, B ≤ 2·10^5.

Samples: (N=3, A=B=2, X=Y=2) → YES; (4, 8, 8, 2, 3) → YES; (4, 100, 100, 1, 1) → NO.

## Answer

Move counts are forced: Alice must make exactly X−1 diagonal and N−X straight moves, Bob Y−1 diagonal and N−Y straight. Call a move pair "type A" if it is Alice-straight or Bob-diagonal (both are served by A-signs) and "type B" otherwise. Whenever the two riders share a cell, one sign serves two moves of the same type, saving one sign; they start together, every sign splits them, and they can rejoin one row later with a pair of moves of one type (the behind rider diagonals, the ahead rider goes straight). If s_A and s_B count the shared cells by sign, feasibility is governed by pair capacities: with k = s_A + s_B shared cells and last shared sign s_k, the A-type pairs consumed total k − [s_k = B], which must fit min(N−X, Y−1), and symmetrically k − [s_k = A] ≤ min(X−1, N−Y); shared rows must be at least two apart, so k ≤ ⌊N/2⌋; the budgets require s_A ≥ (N−X) + (Y−1) − A and s_B ≥ (X−1) + (N−Y) − B (floored at 0); and if Y > X the last shared sign must be A so the final gap has the right sign. The construction packs the shared rows at rows 1, 3, 5, …, puts the forced rejoin pair in each row between them, and pairs up all leftover moves in the remaining tail rows, ordering the pairs so the column gap never hits zero mid-tail (away-moves first, then neutral, then closing). X = Y = 1 and X = Y = N fall out as impossible.

Validation: all 3 official samples behave as required. The YES/NO decision was compared against an exact Pareto DP over (row, Alice column, Bob column) with (A-used, B-used) costs for **all 23,247 parameter combinations with N ≤ 8** — zero mismatches — and every YES placement in those tests plus 60 random large cases (N up to 10^5) was simulated to confirm both riders reach their targets within budget. (An earlier draft with only the two unshared split schemes failed the oracle, e.g. N=4, X=2, Y=3, A=B=2, which needs one rejoin; the shared-cell analysis above is what makes it work.) Nothing was submitted to the judge; solutions are written and tested locally only.

# S244 — Group Photo

Source: HKOI (Senior), Local Competitions — https://judge.hkoi.org/task/S244 (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

2N students with heights 1..2N stand in a front and a back row of N. In the first photo (facing front) the back student in column j is blocked iff the front student there is taller, giving C_j ∈ {0, 1} per column. In the second photo (facing left) a student is blocked iff some taller student stands to their left in the same row — i.e. iff they are not a left-to-right maximum of their row. Given F = Σ C_j, L, the per-column C_j, and the per-row blocked counts R_1, R_2 (or −1 −1 if only L is known), construct a consistent arrangement or report −1.

## Answer

Place the heights in decreasing order. When height v is placed, all taller students are already placed, so v is a left-to-right maximum of its row iff no placed student stands to its left in that row; also v wins its column iff its column-mate is not yet placed. Hence the first height placed in column j must sit in the column's winner row (front iff C_j = 1), the second in the loser row, and the number of records of a row equals the number of placements made while the row's leftmost filled position was still to the right of the new slot.

The solver searches over placements with state (column states, leftmost filled position per row, records still needed per row — N − R_1 and N − R_2, or every split of 2N − L when R is unknown). Placing an available non-record slot is always safe (it never changes the record structure and only unlocks its column-mate), so all such placements are made greedily in a closure step; the search branches only over record placements, most-constrained row first, with the invariant that the records still needed fit into the positions left of the current leftmost filled cell. The first complete placement gives the heights (first placed = 2N, last = 1); if the search space is exhausted the answer is −1.

Verified exhaustively for N ≤ 3 (all C patterns and all R/L combinations against permutation brute force), on sampled N = 4 instances, and on random N = 100 instances whose outputs were all checked. The search is exponential in the worst case (a node cap guards pathological instances), though satisfiable instances in testing solve essentially instantly.

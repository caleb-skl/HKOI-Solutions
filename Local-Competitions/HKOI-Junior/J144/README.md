# J144 Fair Santa Claus

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J144). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Present i contains i chocolate bars (i = 1..N). Give exactly A presents to Alice and the other B = N − A to Bob, minimising the difference between their totals. Output any optimal split. N ≤ 200000.

## Answer

The sums attained by A-element subsets of {1..N} form the entire interval [A(A+1)/2, A(2N−A+1)/2] — an exchange argument (any non-extremal subset can have its sum nudged by 1) — so the best sum is ⌊Total/2⌋ clamped into that interval. To construct it, write the chosen elements as a_j with b_j = a_j − j: the b_j must be weakly increasing between 0 and N − A and sum to S − A(A+1)/2, which a greedy fill from the largest index down produces directly.

Validation: both samples' splits are optimal (difference 1 on an odd total), and 120 random small cases match the optimum found by enumerating all subsets, with every output verified as a genuine partition. Nothing was submitted to the judge; solutions are written and tested locally only.

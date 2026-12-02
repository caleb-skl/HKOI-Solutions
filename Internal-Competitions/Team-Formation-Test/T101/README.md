# T101 Peanuts II

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T101). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

There are P kinds of peanuts (P ≤ 50,000), with P_i peanuts of kind i (P_i up to 2^31 − 1). A friend is satisfied if they receive at least N different kinds of peanuts. Output the maximum number of friends that can be satisfied simultaneously. Time limit 1 s, memory 256 MB.

Samples: P = 2, N = 2, counts 5 and 6 → 5; P = 3, N = 2, counts 3, 4, 5 → 6.

## Answer

Giving a friend more than one peanut of the same kind is never useful, so kind i can serve at most min(P_i, F) of F friends, and F friends are feasible iff Σ_i min(P_i, F) ≥ N·F: necessity is immediate, and sufficiency follows from Gale's theorem for complete bipartite b-matching (with kind capacities min(P_i, F) and every friend needing exactly N kinds, the min-cut conditions reduce to exactly this inequality). Feasibility is monotone in F — dropping one friend from a feasible sharing keeps the rest satisfied — so the answer is found by binary search over F.

Validation: both samples reproduce, and 40 randomised small cases match a max-flow brute force. Nothing was submitted to the judge; solutions are written and tested locally only.

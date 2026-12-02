# M23C1 Aerobatics

Source: Internal Competitions / Special Topics — M23C1 Aerobatics (JOI 2021). Output-only task, 1.000 s / 256 MB as printed (the limit applies to the checker run, not the offline solving).

## Problem

Given N checkpoints at integer coordinates, output an ordering of all of them (a Hamiltonian path) maximising the minimum interior angle over all non-endpoint checkpoints. Six fixed cases are distributed in a zip; case i has parameters N, Z0 (threshold angle) and S (points): (15, 100, 10), (200, 143, 15), (200, 134, 15), (1000, 156, 20), (1000, 150, 20), (1000, 153, 20). Scoring per case: if the achieved minimum angle Z ≥ Z0 the case scores S, otherwise S · f(Z/180) / f(Z0/180) with f(α) = 4α⁴ + α; the total is the sum over the six cases, rounded. The page's sample (7 points; route 5 3 1 7 6 4 2; minimum angle 68.19859 at checkpoint 6) was reproduced exactly by this archive's angle computation before solving. Outputs are submitted as `aerobatics{1..6}.out` files in the zip root, each a permutation of 1…N.

## Answer

`solution.cpp` is the solver used to produce the filed outputs: start from the polar-angle order around the centroid, then simulated annealing with swap / relocate / segment-reverse moves against the objective (minimum angle × 1000 + sum of the 8 smallest angles), maintaining the angle multiset incrementally. Achieved minimum angles, independently re-verified from the filed outputs:

| Case | N | Z0 | Min angle | Est. score |
|------|-----|-----|-----------|------------|
| 1 | 15 | 100 | 92.94 | 8.5 / 10 |
| 2 | 200 | 143 | 131.08 | 11.6 / 15 |
| 3 | 200 | 134 | 118.44 | 10.7 / 15 |
| 4 | 1000 | 156 | 99.16 | 5.9 / 20 |
| 5 | 1000 | 150 | 89.05 | 5.3 / 20 |
| 6 | 1000 | 153 | 96.99 | 6.0 / 20 |

Estimated total ≈ 48 / 100. The small cases land close to their thresholds; the three N = 1000 cases remain well below theirs despite a second, longer annealing run (400 s per case, fresh seeds) that replaced the original outputs for cases 4–6 (82.32 → 99.16, 73.44 → 89.05, 80.69 → 96.99; every replacement independently re-verified). A greedy max-angle-chain start was also tried for these cases and annealed worse (75.45 on case 4), so it was not adopted. These numbers are reported as achieved, not dressed up.

Files: `solution.cpp` (the solver), `aerobatics1.out` … `aerobatics6.out` (the answers).

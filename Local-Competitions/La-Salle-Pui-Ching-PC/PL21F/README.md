# PL21F — Furthest Travel

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL21F). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

A tree has N rooms (2 ≤ N ≤ 3000). Count the sequences r₀, r₁, …, r_T (1 ≤ T ≤ 10¹⁸) such that every r_i is a furthest room from r_{i−1} (maximum distance in edges; any furthest room may be chosen), modulo 1,000,000,007.

## Answer

`solution.cpp` (C++17). The counting collapses onto the diameter path A = p₀, …, p_D = B. Projecting each node v onto the path (index i = (distA − distB + D)/2, height h = distA − i):

- Every furthest node is **peripheral** (eccentricity D), and v is peripheral iff h = min(i, D − i).
- Peripheral nodes split into classes L (2i < D), R (2i > D), C (2i = D). The partners of an L node are exactly R ∪ C; of an R node exactly L ∪ C; of a C node exactly L ∪ R ∪ (C outside its own branch at the centre) — two C nodes in the same branch at p_{D/2} are closer than D, the one subtlety in the structure.
- The furthest set of *any* node depends only on its projection side: side A → R ∪ C, side B → L ∪ C, centre → L ∪ R ∪ C minus its own branch's share of C.

So per-node walk counts on the peripheral classes follow a small linear recurrence. With l = |L|, r = |R|, centre branches grouped by their peripheral-node count σ (m_σ branches, and S_C = Σ σ·m_σ·F_σ):

- fL′ = r·fR + S_C
- fR′ = l·fL + S_C
- F_σ′ = l·fL + r·fR + S_C − σ·F_σ

The matrix has size 2 + (number of distinct σ) ≤ 2 + √(2N); raise it to the power T − 1 and combine with the numbers of starting nodes on each side (centre starts in a branch β lose the term σ_β·F_{σ_β}).

## Verification

Both samples reproduce (6; and 207959545 for the K₁,₃ star at T = 28). The structural facts were verified on 500 random trees (furthest sets computed from all-pairs distances). The full solution was checked against brute force — walk counting by matrix exponentiation of the actual furthest graph — on 120 random trees (N ≤ 9) with T up to 10¹⁸: 0 mismatches. N = 3000 instances run instantly.

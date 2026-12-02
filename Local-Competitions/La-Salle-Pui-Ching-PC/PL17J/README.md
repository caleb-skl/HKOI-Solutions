# PL17J — Juicy Candies

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL17J). Time limit 2.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Given B blueberry, R raspberry and S strawberry candies (1 ≤ B, R, S ≤ 200), consider all strings using all of them with no two adjacent equal. Output the K-th lexicographically smallest such string (B < R < S), 1 ≤ K ≤ 10¹⁸, or "None" if fewer than K exist.

Samples: (1,1,1,K=1) → BRS; (3,1,1,1) → BRBSB; (1,4,1,1) → None; (2,3,4,40) → SBRSRSBSR; (7,7,7,777) → BRBRBRSRSBSRSBRSBSBSR; (7,7,7,7777) → BRBRSRBSRSRBRBSRSBSBS; (7,7,7,177777) → RSBRBSRSRBSRBRSBSBSBR.

## Answer

`solution.cpp` (C++17). Let F(b, r, s, f) be the number of valid strings using b B's, r R's, s S's whose first letter differs from f, capped at 10¹⁸ (enough, since K ≤ 10¹⁸). F(0,0,0,f) = 1 and F(b, r, s, f) = Σ over letters c ≠ f with count left of F(counts − c, c); fill by increasing b + r + s into a flat (B+1)(R+1)(S+1)×3 array (at most ~195 MB at the maximal input). Then build the answer greedily: at each position try B, R, S in order (skipping the previous letter and exhausted flavours), subtracting each skipped block's count from K; if every block is skipped, fewer than K strings exist and the answer is "None".

## Verification

All seven samples reproduce exactly. Against full enumeration in Python for every (B, R, S) with counts in [1, 4] and every K from 1 to total+1 (5,194 checks, including the None cases): 0 mismatches. Maximal input (200, 200, 200) completes in ~1 s on a shared VM.

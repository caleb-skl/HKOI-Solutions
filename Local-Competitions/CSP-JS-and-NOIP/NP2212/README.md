# NP2212 — 策略遊戲 (game)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2212). Time limit 1.000 s, memory 256 MB. File I/O: read from game.in, write to game.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

Arrays A (length n) and B (length m) define C_ij = A_i · B_j. In each of q rounds (n, m, q ≤ 10⁵), given l1..r1 and l2..r2, L first picks x in [l1, r1] to maximise, then Q picks y in [l2, r2] to minimise, the score C_xy. Output each round's value under optimal play, i.e. max_x min_y A_x · B_y. Values up to 10⁹ in absolute value.

Samples: → 0, 4; and → 0, −2, 3, 2, −1.

## Answer

`solution.cpp` (C++17). For fixed x, the minimum over y is A_x · Bmin if A_x > 0, A_x · Bmax if A_x < 0, and 0 if A_x = 0, where Bmin/Bmax are the extremes of B over [l2, r2]. As a function of a = A_x this is linear on each side of 0, so over x ∈ [l1, r1] the maximum is attained at one of five candidates: the range minimum of A, the range maximum of A, the smallest positive A in range, the largest negative A in range, or 0 when some A_x = 0. The endpoints alone are not enough — the zero-adjacent values matter (sample 2's first query is won by the A_x = 0 row). A segment tree over A maintains exactly these five values per interval; B's range extremes come from sparse tables. O((n + m) log + q log n), products fit in int64.

## Verification

Both samples reproduce (all 7 queries). 40 random instances against per-query brute force over the submatrix: 0 mismatches.

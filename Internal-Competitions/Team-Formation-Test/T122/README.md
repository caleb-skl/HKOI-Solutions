# T122 CD8+ Count

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T122). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Two arrays of N hourly increases (viral load and CD8+ count, values 0..500) are given. An interval is "stable" if the viral-load sum equals the CD8+ sum over it. The degree of stability of [L, R] is the number of stable sub-intervals inside it. Answer Q queries (N ≤ 2000, Q ≤ 500,000 in the TFT subtasks; an extra subtask beyond the TFT has N ≤ 100,000). Time limit 1 s, memory 256 MB.

Samples: the statement's example (viral 1 2 1 3 3 1, CD8 2 1 2 2 2 2) gives degree 1 for [1, 2] and 4 for [2, 6] (the stable sub-intervals [2,3], [3,4], [5,6], [3,6]); a second sample with N = 10 gives 27, 11, 1, 3, 1 for its five queries.

## Answer

With d_i = viral_i − CD8_i and prefix sums P, a sub-interval is stable iff its two bounding prefix sums are equal, so a query [L, R] asks for the number of equal pairs among P[L−1..R]. This is answered offline with block precomputation over the prefix array (size N + 1): F[i][j] = the equal-pair count over whole blocks i..j, computed with one frequency sweep per left block. A query takes F over its middle blocks and adds the at most 2B edge elements, whose counts inside the middle come from per-value position lists via binary search (B ≈ (N+1)/√Q balances the precomputation against the per-query edge work). Values are coordinate-compressed; answers are 64-bit.

Validation: both samples reproduce exactly, and 60 randomised small cases (N ≤ 40, values 0..5) match a brute-force pair count for every query. Nothing was submitted to the judge; solutions are written and tested locally only.

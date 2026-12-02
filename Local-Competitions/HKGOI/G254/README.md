# G254 — Pyramidal Sequence

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G254). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

The N-pyramidal sequence rises 1, 2, …, N and then falls back toward 1 and repeats infinitely. Given A_1 … A_M (1 ≤ N ≤ 10^9, 1 ≤ M ≤ 100000, 1 ≤ A_i ≤ N), find the smallest k such that A is a subsequence of S_1 … S_k.

Note the exact period: the page's own examples (N = 4: 1, 2, 3, 4, 3, 2, 1, 2, 3, 4, 3, 2, 1, …; N = 2: 1, 2, 1, 2, …) show the endpoints 1 and N occur **once** per period, so the period is 2N − 2, not 2N − 1. A first research pass misread Sample 1's input as "5 5" and, under a 2N − 1 period, flagged the sample as contradictory; a digit-by-digit re-read established the input is "4 5", and with the correct period both samples are fully consistent (the worked example in the description matches A = [2, 4, 3, 2, 1] at indices [2, 4, 5, 6, 7] for N = 4).

## Answer

`solution.cpp` (C++20). Within one period (length P = 2N − 2), value v sits at 0-based offsets v − 1 and 2N − 1 − v (the second coincides with the first for v = N and lies outside the period for v = 1). Greedy matching is optimal for subsequence embedding, so each A_i jumps to its earliest occurrence after the previous match, computed in O(1) from the two offsets. N = 1 is the degenerate all-ones case (answer M).

## Verification

Both samples reproduced (7 and 8). 400 random small instances (N ≤ 9, M ≤ 12) match a direct simulation of the sequence.

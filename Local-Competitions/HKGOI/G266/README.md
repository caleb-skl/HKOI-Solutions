# G266 — Full Speed Ahead

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G266). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A vehicle starts at speed S_0. Each hour it chooses an integer speed S_i with 0 ≤ S_i ≤ M and |S_i − S_{i−1}| ≤ A; the trip must end with S_T ≤ A (able to stop). Given the total distance D (input is four lines: D, S_0, M, A; D up to 10^18, the rest up to 10^9), find the minimum number of hours T, or output −1 if no trip covers exactly D.

## Answer

`solution.cpp` (C++20). For fixed T the achievable sums form a contiguous interval [lo(T), hi(T)]:

- lo(T) is the sum of the pointwise-minimal descent S_i = max(0, S_0 − iA); a trip of length T can end at all iff S_0 − TA ≤ A.
- hi(T) is the sum of the pointwise-maximal envelope E_i = min(M, S_0 + iA, A + (T − i)A) — start ramp, ceiling, and the descent needed to finish — evaluated in O(1) by splitting at the three bounds' crossing points (128-bit arithmetic).

Both bounds are nondecreasing in T, so the answer is T_0 = max(T_end, smallest T with hi(T) ≥ D), valid iff lo(T_0) ≤ D; otherwise no T works and the answer is −1 (for larger T, lo only grows; for smaller T, hi or the ending constraint already fails). Sample 3 is the pure lo obstruction: S_0 = 6, A = 1 forces a minimum distance of 5+4+3+2+1 = 15 > 14.

## Verification

All three samples reproduced (3, 4, −1), and 400 random small instances (D ≤ 40, speeds ≤ 8) match an exact DP over (last speed, sum) states, including the impossible cases — this also confirms the contiguity of the achievable-sum interval.

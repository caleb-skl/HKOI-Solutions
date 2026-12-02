# S164 — Alice's Meal

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S164). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

For a window (contiguous segment, per the in-text example) of length K, the satisfaction is Σ_{i=1..K} i × (i-th dish in the window). Given N ≤ 10^5 dishes with tastiness up to 10^9, output the maximum satisfaction over all windows.

## Answer

`solution.cpp` (C++20) slides the window in O(N): with W(s) the satisfaction of the window starting at s and S(s) the plain sum of its dishes, W(s+1) = W(s) − S(s) + K·D_{s+K}. All values fit in 64-bit (the maximum is below 10^9 · K(K+1)/2 ≤ 5×10^18).

## Verification

Both judge samples reproduced. 200 random instances match brute force over all windows.

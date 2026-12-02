# S103 — Flexibility

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S103). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Tux (weight W) stands on the left pan of a balance. Place each mass A_i (A_{i+1} ≥ 3A_i, N ≤ 35) on the left pan, the right pan, or neither, so the pans balance: W + left = right. Output any solution, or "Impossible".

## Answer

`solution.cpp` (C++20). Writing the balance as Σ ε_i A_i = W with ε_i ∈ {−1, 0, +1}: since A_{i+1} ≥ 3A_i, the masses smaller than A_i sum to less than A_i/2, so when processing masses from the largest down, the coefficient of each mass is forced — if the remaining target exceeds what the smaller masses can adjust, this mass must go on the appropriate side; if it is within their range it must be skipped. If the target is not exactly met at the end, the answer is Impossible. Arithmetic is 128-bit (A_i up to 2^60).

## Verification

Both samples reproduced. 300 random small cases (N ≤ 8) agree with brute force over all 3^N placements, and every produced placement is checked to balance.

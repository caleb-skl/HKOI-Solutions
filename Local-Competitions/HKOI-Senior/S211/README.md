# S211 — Skyscraperhenge

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S211). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N zones in a circle, building heights A_i. A drone starts in zone 0 at height H + 0.5 (H ≥ A_0) and repeats a command string S (length K, letters D/N) forever: D descends by 1 (crash `TOP` x if the new height is below A_x in the current zone x), N moves to the next zone (crash `SIDE` x if the height is below A_x on entering x). Output `FOREVER`, or the crash kind and zone.

## Answer

`solution.cpp` (C++20). Track the integer height parameter h (actual height h + 0.5): both crash tests reduce to h < A_zone at the moment of the check. Let d = #D and m = #N in S. Cycle c starts at zone (c·m) mod N with height H − c·d. For each step j precompute U_j (checked zone's offset from the cycle start) and W_j (D-count at the check); a cycle crashes iff max_j (W_j + A[(s + U_j) mod N]) > its start height. Steps with equal W_j have contiguous U_j, so the max is evaluated level by level with O(1) range-max queries on a sparse table over the doubled A array. Start zones repeat with period L = N / gcd(N, m); the first crashing cycle of each residue class is computed arithmetically, the minimum wins, and that single cycle is simulated step by step for the exact crash. The all-N case (FOREVER or the first too-tall zone) and all-D case are handled directly.

## Verification

All 4 judge samples reproduced. 600 random small instances match a direct step-by-step simulation exactly (crash kind and zone, or FOREVER). A maximum-size random instance (N = K = 100,000, H = 2×10^9) answers in 0.07 s.

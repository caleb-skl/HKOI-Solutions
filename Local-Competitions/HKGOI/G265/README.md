# G265 — Mini Metro

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G265). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N stations stand on a circle; type i must be assigned to exactly A_i of them (ΣA_i = N, N ≤ 100000). A type-i passenger at a station travels clockwise to the nearest type-i station; T is the maximum, over all types and starting stations, of that distance. Output the minimum possible T and an assignment attaining it (special judge).

## Answer

`solution.cpp` (C++20). The optimum is the lower bound T* = max_i ⌈N/A_i⌉ − 1 (the gaps of type i sum to N, so some gap is at least ⌈N/A_i⌉; write g = T* + 1). The construction aims for every gap ≤ g:

1. **Zero-slack types** (A_i · g = N) must have all gaps exactly g, i.e. they form a coset of gℤ_N; they are placed on spread cosets first and fixed.
2. **G-tight types** (⌈N/A_i⌉ = g) have all gaps in {g−1, g}; each is placed on a rotation of its mechanical set {⌊jN/A_i⌋} that avoids the occupied positions, in increasing slack order, and fixed.
3. The remaining types are spread over the free positions by smooth weighted round robin, then a deterministic simulated-annealing repair (fixed-seed splitmix64, swaps of unfixed positions, energy = Σ max(0, gap − g)² with O(log N) incremental updates) drives the violation to zero; if the fixed tight types make that impossible, the annealing escalates by unfixing everything except the zero-slack cosets and resuming from the best layout.

The printed T is recomputed from the final arrangement, so the output is always a valid assignment with its true T.

## Verification

- The bound is the true optimum for **every** composition with N ≤ 10 (exhaustive brute force, 1,023 compositions) and the solver attains it on all 2,047 compositions with N ≤ 11 and on 600 random instances with N ≤ 300.
- Large structured cases attain the bound, including (25000, 37500, 37500), (20000×5), (50000, 25000, 25000) and (99999, [1, 99999]) at N ≈ 100000, in well under a second.
- All three samples reproduced.

## Known limitation

On large instances with **two or more g-tight types whose slacks differ** — e.g. (A_1, A_2, A_3) = (25002, 25001, 49997) at N = 100000, or (252, 251, 497) at N = 1000 — the bound is achievable (verified for the N = 1000 case by an exact ILP solve), but the annealing does not organise the types' short gaps into a compatible pattern and the solver outputs T* + 1 instead of T*. No instance with a larger excess was observed. A fully deterministic construction for mixed-slack tight types remains an open problem for this archive entry.

# PL21H — How to Get Rice

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL21H). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

On a 1×N board (1 ≤ N ≤ 10⁹) a piece starts on cell 1 with R = 1 grain of rice and a multiplier K = 1. Each move is either: step 1 cell right, R += 1, K += 1; or jump K cells right, R ×= K, K unchanged. The piece must land exactly on cell N. Maximise the final R, output modulo 1,000,000,007.

## Answer

`solution.cpp` (C++17). The optimum is attained by one of two strategy families:

- **A(K)**: step until the multiplier is K (reaching cell K with R = K), jump with K as often as possible, and finish with single steps: value K^⌊N/K⌋ + (N mod K).
- **B**: step, jump once with K = 2, step again (reaching cell 5 with R = 5, K = 3), then jump with 3 as often as possible and finish with steps: value 5·3^⌊(N−5)/3⌋ + ((N−5) mod 3).

For N ≤ 400 all families are compared exactly with a hand-rolled big integer. For N > 400 only K ∈ {2, 3, 4} and family B can win — for K ≥ 5 the growth rate ln K / K is below ln 3 / 3, so A(3) dominates those families once N ≥ 25 — and their values are compared by long-double logarithms (the only exact tie, A(2) versus A(4), has equal values). The winning value is then evaluated modulo 1,000,000,007 by fast exponentiation.

## Verification

Both samples reproduce (5 → 5; 6 → 9). The family characterisation was verified against an exact (position, K) dynamic program for **every** N ≤ 400, and the solution's outputs agree with that DP (mod 1,000,000,007) at all tested N up to 1000, including across the N = 400 implementation boundary.

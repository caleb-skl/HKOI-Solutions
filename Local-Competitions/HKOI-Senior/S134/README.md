# S134 — Unfair Santa Claus

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S134). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Candies valued 1..N (the input gives a permutation, so the set is always {1..N}) are handed out in an order we choose. Each candy goes to the child with the smaller current total; ties go to Alice. Output an ordering maximising Alice's total minus Bob's total.

## Answer

`solution.cpp` (C++20) outputs an explicit optimal ordering. Writing d = Alice − Bob, a candy reaches Alice iff d ≤ 0, so d ≤ N always; d = N requires the last candy N to be taken at d = 0, i.e. an equal split of the rest, possible iff N(N−1)/4 is an integer. The optimum is N for N ≡ 0, 1 (mod 4) and N−1 otherwise. Constructions use the zero-return block (a, a+1, a+3, a+2): N ≡ 1 (mod 4) stacks blocks then N; N ≡ 3 (mod 4) stacks blocks, then (N−2, N−1), then N; N ≡ 0 (mod 4) uses the prefix (1,2,3) and pairs (2k+1, 2k) whose end states cycle 1, 0, 1, 0…, then N; N ≡ 2 (mod 4) uses (1,3,2), blocks, and the closing triple (N−2, N−1, N).

(Page inconsistency: the printed 50% subtask bound N ≤ 2,000,000,000 exceeds the printed all-cases bound N ≤ 10^9.)

## Verification

Simulated output matches the optimum for every N ≤ 9 by exhaustive permutation search, agrees with subset-DP optima at N = 10, 11, 13, 14, and hits the proven target value for all N up to 1003.

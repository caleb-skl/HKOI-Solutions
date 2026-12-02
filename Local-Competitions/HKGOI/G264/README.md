# G264 — Infinite Whack-A-Mole

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G264). 2026 HKOI Heat Event (Senior). Time limit 1.000 s, memory 1024 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Infinitely many holes; initially exactly one mole is in hole 1. Whacking a mole in hole i (1 ≤ i ≤ N) takes 1 minute, removes it, and makes 2 moles appear in hole i + 1. Given N and M (both up to 10^18), output the minimum minutes until hole N contains exactly M moles at some moment, or −1 if that can never happen.

## Answer

`solution.cpp` (C++20). Write w[i] for the whacks in hole i. Hole i receives 2·w[i−1] moles, so w[1] ≤ 1 and w[i] ≤ 2·w[i−1], and hole N's count is 2·w[N−1] − w[N]. Minimising Σw[i] subject to 2·w[N−1] − w[N] = M: for fixed a = w[N−1] the cheapest upstream chain is forced backwards, w[i] = ⌈w[i+1]/2⌉, and the total S(a) + 2a − M is nondecreasing in a, so the optimum is a = ⌈M/2⌉ with w[N] = 2a − M. It is feasible iff a ≤ 2^(N−2) (the chain must reach w[1] ≤ 1); for N ≥ 61 this always holds since a ≤ 5·10^17 < 2^59. The chain sum is evaluated in O(log M) halvings — once it reaches 1 every remaining hole contributes exactly 1. For N = 1, hole 1 starts with its single mole: the answer is 0 iff M = 1, else −1.

(The page's subtask table has cosmetic defects: subtasks 3 and 4 print identical constraints with different points, the points sum to 95 rather than 100, and subtask 3's claim "It is always possible for Alice to win" fails for N = 1, M = 2. The statement and samples are unaffected.)

## Verification

All five samples reproduced (7, 4, 11, −1, 0). Exhaustive search over all whack vectors for N ≤ 5, M ≤ 16 agrees with the formula on every case.

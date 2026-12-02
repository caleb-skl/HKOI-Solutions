# NP2101 — 分糖果 (candy)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2101). Time limit 1.000 s, memory 512 MB. File I/O: read from candy.in, write to candy.out. (The problem statement is © China Computer Federation.)

## Problem

There are n ≥ 2 children. Choose k with L ≤ k ≤ R (n ≤ L ≤ R ≤ 10⁹). The k candies are shared round by round — while at least n remain, every child takes one — and the remainder left in the basket is your reward. Maximise the reward.

## Answer

`solution.cpp` (C++17). The reward for k is k mod n. Residues increase by 1 per step, so with r₀ = L mod n and len = R − L, the maximum is n − 1 if r₀ + len ≥ n − 1 (the interval reaches a number ≡ n − 1), and r₀ + len otherwise. O(1).

## Verification

Both samples reproduce (6 and 8). 300 random instances against direct enumeration of k mod n over [L, R]: 0 mismatches.

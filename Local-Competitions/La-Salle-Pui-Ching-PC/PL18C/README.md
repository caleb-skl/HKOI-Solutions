# PL18C — Consecutive Numbers

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL18C). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

For each of Q ≤ 10⁵ queries, given X ≤ 10⁹, decide whether X can be written as a sum of at least two consecutive positive integers (Yes/No).

Sample: X = 1, 2, 10, 20, 100, 200 → No, No, Yes, Yes, Yes, Yes.

## Answer

`solution.cpp` (C++17). Classical theorem: X is such a sum iff X has an odd divisor greater than 1, i.e. iff X is not a power of two (a sum of L ≥ 2 consecutive positive integers starting at a ≥ 1 is L·a + L(L−1)/2; conversely any odd divisor yields a representation). So the answer is No iff (X & (X−1)) == 0.

## Verification

Sample reproduces. All X from 1 to 1000 against brute-force search over all starts and lengths: 0 mismatches.

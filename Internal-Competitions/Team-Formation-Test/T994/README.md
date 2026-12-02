# T994 01 string

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T994). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Count the binary strings of length L ≤ 35 with exactly M ones (M + N = L) such that every prefix contains at least as many ones as zeros (2 · (ones in prefix) ≥ prefix length).

Sample: L = 5, M = 3, N = 2 → 5.

## Answer

DP over (balance = ones − zeros so far, ones used): append 1 to raise the balance, append 0 only when the balance is positive. Counts fit in 64 bits (at most C(35, 17) ≈ 4.5 × 10⁹).

Validation: the sample reproduces, and all (L, M) with L ≤ 12 match exhaustive enumeration. Nothing was submitted to the judge; solutions are written and tested locally only.

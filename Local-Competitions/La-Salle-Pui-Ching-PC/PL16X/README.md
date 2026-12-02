# PL16X — Multiple of 3

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL16X). Time limit 1.000 s, memory 64 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Given an integer N with 0 ≤ N ≤ 10^100 (up to 101 digits), output Yes if N is a multiple of 3, otherwise No.

Samples: 1 → No; 2016 → Yes; 123456789012345678901234567890 → Yes.

## Answer

`solution.cpp` (C++17). Read N as a string and apply the digit-sum rule: N is a multiple of 3 iff its digit sum is.

## Verification

All three samples reproduce.

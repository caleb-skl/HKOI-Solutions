# S041 — Credit Card

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S041). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A number is valid iff (sum of digits in even positions) − (sum of digits in odd positions) is divisible by 11, positions counted from the right with the units digit as position 1 (the direction is pinned by the statement's worked example, not the prose). Given the first N digits (2 ≤ N ≤ 200, leading zeros possible), find the check digit d to append, or −1 if none works.

## Answer

`solution.cpp` (C++20). The check digit lands at position 1 (odd). Try d = 0..9 directly against the definition and output the first that works; since d enters the odd sum linearly, at most one residue class mod 11 can work, and it fails exactly when the required residue is 10 (Sample 2).

## Verification

Both samples reproduced. 300 random digit strings (including leading zeros) match an independent implementation of the definition.

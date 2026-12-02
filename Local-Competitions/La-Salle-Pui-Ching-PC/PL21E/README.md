# PL21E — Escape the Cube

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL21E). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

A room's serial is three 3-digit numbers. Its initial (x, y, z) coordinates are the digit sums of the three numbers. It then makes M moves (0 ≤ M ≤ 10¹⁸). For move i, each coordinate changes by a digit difference of its own serial number: if i mod 3 = 1, the first digit minus the second; if i mod 3 = 2, the second minus the third; if i mod 3 = 0, the third minus the first. Output the final position.

## Answer

`solution.cpp` (C++17). The three deltas of any full 3-move cycle sum to (d₁ − d₂) + (d₂ − d₃) + (d₃ − d₁) = 0, so whole cycles cancel: the answer is the initial position plus the first M mod 3 deltas of a cycle. O(1).

## Verification

All three samples reproduce (8 11 10; 6 16 4; 14 3 6). 120 random serials with M up to 10⁶ against step-by-step simulation: 0 mismatches.

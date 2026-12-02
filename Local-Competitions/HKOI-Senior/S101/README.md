# S101 — Squares Dartboard

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S101). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Centred square borders: type A with max(|x|,|y|) = d (area 4d²), type B (rotated 45°) with |x|+|y| = d (area 2d²), each worth p points. A dart on any border scores 0; otherwise it scores the points of the least-area border strictly containing it; outside all borders it scores 0. Sum over all darts.

## Answer

`solution.cpp` (C++20). Border hits are tested with hash sets of the d values per type. For each type the least-area strict container is the border with the smallest d exceeding the dart's measure (max(|x|,|y|) for A, |x|+|y| for B), found by binary search in the sorted border list; the better of the two types wins. (If two borders share type and d, the larger p is kept — the page does not address that tie.)

## Verification

The sample gives 33. 300 random small cases match a brute-force per-dart scan.

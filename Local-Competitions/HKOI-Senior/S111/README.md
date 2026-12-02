# S111 — Nuclear Reactor

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S111). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

M particles with strengths sit at integer points in an N × N reactor. Insert a separator — vertical x = a (Dir = 0) or diagonal of slope +1 through (a, 0) (Dir = 1) — so the total strengths on the two sides are equal; particles on the line are absorbed. Output any valid integer a, or "OH NO".

## Answer

`solution.cpp` (C++20) aggregates strengths by x (Dir = 0) or by d = x − y (Dir = 1), sorts the keys, and scans for a key or an inter-key gap with 2·(sum below) + (sum at) = total. (The diagonal's slope is +1, as Sample 2 pins down; the page's "two integers" for the three-value first line is a misprint.)

## Verification

Both samples reproduced (2 and 0). 400 random particle sets pass a validity check against a brute-force scan of all intercepts.

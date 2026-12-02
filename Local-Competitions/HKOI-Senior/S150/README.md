# S150 — Enumeration

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S150), "Enumeration (2014/15 Senior)". Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Print N lines (1 ≤ N ≤ 10000); line i contains i integers, the last of which is 1, and each integer equals the one on its right plus (i − 1).

## Answer

`solution.cpp` (C++20): position j of line i holds 1 + (i − 1)(i − j). The output (about N²/2 numbers) is assembled in one buffered string.

## Verification

The judge sample (N = 4) is reproduced exactly.

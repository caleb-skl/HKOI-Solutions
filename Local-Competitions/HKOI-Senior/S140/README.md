# S140 — Enumeration (2014 Senior)

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S140). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Output an N × N grid of integers (1 ≤ N ≤ 10): the last integer of the last line is 1; in the i-th line, consecutive integers differ by i, and the last integer is i greater than the first integer of the next line.

## Answer

`solution.cpp` (C++20). The sample contradicts the top-down reading of "i-th line" and fits exactly with i counted from the bottom (bottom line i = 1: step 1, ending in 1; each line above steps up by its own index). The solution builds the lines from the bottom: line i ends at (first integer of the line below) + i and steps by i.

## Verification

The judge sample (N = 4) is reproduced exactly.

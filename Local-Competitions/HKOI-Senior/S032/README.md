# S032 — Project

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S032). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

n processes (n ≤ 1000); process i costs a per week and runs from week b to week c inclusive (weeks within 1..1000). Find the largest total amount spent in any single week.

## Answer

`solution.cpp` (C++20). A difference array over the 1000 weeks accumulates each process's cost over its span; the answer is the maximum prefix sum.

## Verification

The sample (15, at week 5) is reproduced. 100 random instances match naive per-week totals.

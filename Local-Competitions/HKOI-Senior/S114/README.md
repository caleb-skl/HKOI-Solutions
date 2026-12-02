# S114 — Circular Circuit

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S114). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Arrange the given voltages in a circle so that every component is stable: the (absolute) difference between its two neighbours is at most C. Output any stable arrangement, or -1. (The sample pins the reading: the condition involves the two neighbours only, not the component itself.)

## Answer

`solution.cpp` (C++20). The condition couples positions at distance 2, so the even positions and the odd positions each form a cyclic sequence with adjacent differences ≤ C (for odd N the step-2 walk is one cycle through all positions). A sorted group has such a cycle iff all its gaps and all its 2-step gaps are ≤ C (zigzag construction: w0, w2, w4, …, then odd indices descending). For even N the two groups are forced to be the contiguous sorted halves — a gap or 2-step gap inside a half would make the two cycles cross a cut at least four times in total while at most two edges can cross it — so feasibility is exactly the two halves each passing the cycle test.

## Verification

The sample input yields a stable arrangement (checked position by position). 500 random small cases (N ≤ 8) agree with brute-force permutation search, both for feasibility and for the validity of the produced arrangement; the underlying decision rule also matched brute force on 6,000 random cases during development.

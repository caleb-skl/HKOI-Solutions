# S102 — Igloo

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S102). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

2^N penguins play a single-elimination tournament: adjacent labels play each round, the taller wins, ties go to the smaller contestant number, winners are relabelled in order. Penguins from the Igloo of Tux have height 600; if at any moment exactly one non-Tux penguin remains, it becomes champion immediately. Output the champion's (original) contestant number.

## Answer

`solution.cpp` (C++20) simulates the tournament directly (2^N ≤ 2^20), tracking the number of surviving non-Tux penguins. The automatic-champion check is applied before the first round and after each round (the page does not pin down mid-round timing; its sample triggers after round 2). Label order and original-number order coincide among survivors, so the tie-break is unambiguous.

## Verification

The sample (N = 3, igloos 80×2, 600×2, 40×1, 50×3) gives 6. 300 random tournaments match an independent simulation.

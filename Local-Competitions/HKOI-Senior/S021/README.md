# S021 — Amida de Go

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S021). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Ghost leg / amidakuji. Part 1: given n vertical lines and m rungs (a, b) — a rung joining lines a, a+1 at level b — output the final permutation (the starting number ending at each column). Part 2: given a target permutation for a fresh instance, output a set of at most 10000 rungs producing it, with no two rungs at the same level sharing a vertical line.

## Answer

`solution.cpp` (C++20). Part 1: sort rungs by level and apply each as a swap of the tokens in adjacent columns. Part 2: bubble each required token left into its target column with adjacent swaps, giving every swap its own successive level — at most n(n−1)/2 ≤ 4950 rungs for n ≤ 100, and distinct levels trivially satisfy the validity rule.

## Verification

The sample is reproduced exactly, including Part 2's rungs. 200 random instances: Part 1 matches tracing each start token down the ladder; Part 2's emitted rungs are simulated and always produce the target permutation.

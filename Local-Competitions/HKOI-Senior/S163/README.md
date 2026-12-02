# S163 — Arithmetic Sequence

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S163). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given R and N (N ≤ R ≤ 2×10^6; a valid sequence is guaranteed to exist), output N pairwise distinct integers in [1, R] containing no indices i < j < k with S_i, S_j, S_k in arithmetic progression (2·S_j = S_i + S_k).

## Answer

`solution.cpp` (C++20) outputs a prefix of the permutation of [1, R] defined recursively: odds first (2·π(⌈R/2⌉) − 1), then evens (2·π(⌊R/2⌋)). In any triple with 2b = a + c, the outer terms have the same parity, so the triple lies entirely in the odds block or the evens block and reduces to a smaller instance; a mixed-parity triple would need an even term before an odd one, which the block order forbids. Any prefix inherits the property.

## Verification

Exhaustive checks for all R ≤ 60 (full permutations) and 60 random (R, N) pairs confirm distinctness, range and the absence of AP triples (checked via midpoint positions). R = N = 2×10^6 builds in ~0.46 s.

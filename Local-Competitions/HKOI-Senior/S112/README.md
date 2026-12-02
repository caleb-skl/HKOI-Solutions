# S112 — Spectrum Identification

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S112). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

An observed spectrum S of length N (≤ 2×10^5) over {B, W, G} is compared with the infinite repetition of a basic spectrum P of length M (≤ 2000), started at any of its M positions. Find the minimum number of mismatching positions.

## Answer

`solution.cpp` (C++20). Grouping positions by i mod M, rotation r matches Σ_c cnt[c][P[(c+r) mod M]], where cnt[c][colour] counts positions i ≡ c (mod M) of S with that colour. The best rotation is found in O(M²); the answer is N minus its matches.

## Verification

The sample gives 3. 300 random small cases match brute force over all rotations.

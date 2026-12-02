# S143 — Input Method

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S143). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A dictionary of N words of length L is given. Each of W typed words differs from exactly one dictionary word in exactly one letter position (a guaranteed unique Hamming-distance-1 match). Output the correct word for each typed word. N, W ≤ 20000, L ≤ 50.

## Answer

`solution.cpp` (C++20) indexes every dictionary word under L keys — the word with position p replaced by a sentinel, prefixed by p — in a hash map. A typed word looks up its own L masked keys; the unique candidate at Hamming distance exactly 1 is the answer (candidates are verified by direct comparison, so hash collisions in the key space are harmless).

## Verification

Judge sample reproduced. 60 random dictionary/query tests all match the planted originals.

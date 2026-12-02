# S131 — Bacteria Research

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S131). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Two sets A and B of N genes each (N ≤ 7), genes given as digit strings (leading zeros possible, e.g. 09). Pair each A gene with a distinct B gene; the bacterium number is the concatenation of the two strings read as a number (the page's example: 0 and 95 combine into 095). Maximise the GCD of the N bacterium numbers; output the GCD and the N numbers.

## Answer

`solution.cpp` (C++20) reads the genes as strings, enumerates all N! pairings (≤ 5040), and keeps a pairing with the maximum GCD, printing its bacterium values in A order without leading zeros (as the samples do).

## Verification

Both judge samples reproduced exactly, including the GCDs 479 and 1999 and the bacterium values (sample 2's values match as a set; the page does not fix an output order).

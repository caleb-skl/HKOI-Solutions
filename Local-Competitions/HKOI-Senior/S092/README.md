# S092 — Santa's Gifts

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S092). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Gifts are loaded in order; each gift goes onto the smallest-labelled cart whose width is at least the gift's size and whose remaining volume is at least the size, or is left out (output 0). (The input section says the sizes line holds "M integers"; it must be N — the sample has N = M = 5.)

## Answer

`solution.cpp` (C++20). The fit condition is exactly cap_j = min(W_j, remaining volume_j) ≥ size, so a segment tree over cart labels storing the maximum cap finds the smallest suitable label in O(log M); loading a gift updates one leaf.

## Verification

The sample gives 3, 1, 2, 1, 1. 200 random cases match a naive cart scan.

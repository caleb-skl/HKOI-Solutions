# S153 — Secret Message

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S153). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

s (uppercase letters plus one ".") was encoded as b, the last column of the lexicographically sorted rotations of s, with "." sorting before the letters (as in the page's worked example: BCAAD. encodes to DCA.BA). Given b (length up to 10^5), recover s.

## Answer

`solution.cpp` (C++20) is the standard inverse Burrows–Wheeler transform: build the LF mapping by counting sort, find the row whose last character is ".", and walk the LF mapping to read s backwards.

## Verification

Both judge samples and the worked example are reproduced (PH.EL → HELP., BBA.AA → ABAAB., DCA.BA → BCAAD.). 300 random strings match a brute-force forward encoding. Note: the page's sentence "the last character of b is the last character of s" contradicts its own worked example (b = DCA.BA ends in A, s ends in "."); the example and samples govern.

# PL18K — Kids' Entertainment

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL18K). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Numbers from 00 to 99 are formed with toothpicks as seven-segment digits, one toothpick per lit segment, always using exactly two digits. The left part of a digit is its two left vertical segments (upper-left f, lower-left e); the right part is its two right vertical segments (upper-right b, lower-right c). If the right part of the tens digit X and the left part of the ones digit Y are identical patterns, the two parts merge and share their toothpicks — except when X = 1, which is never merged. For each of T queries, output the number of toothpicks needed, merging whenever possible.

Sample: 10, 00, 24, 88, 89, 75, 33, 11 → 8, 10, 8, 12, 13, 8, 10, 4.

## Answer

`solution.cpp` (C++17). Precompute each digit's segment count (0:6, 1:2, 2:5, 3:5, 4:4, 5:5, 6:6, 7:3, 8:7, 9:6) and its left/right part patterns as 2-bit masks (upper bit, lower bit): left = (f, e), right = (b, c). The answer is seg(X) + seg(Y), minus the number of lit segments in the shared part when X ≠ 1 and right(X) = left(Y).

## Verification

Sample reproduces exactly (all eight queries, including the non-merges 89, 75, 33 and the X = 1 exceptions 10, 11). The segment tables were cross-checked against the statement's worked 2–4 merge example (right(2) = left(4) = upper-on/lower-off, saving 1).

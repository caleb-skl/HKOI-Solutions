# G262 — Removing Letters

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G262). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given exactly three strings S_1, S_2, S_3, make them "beautiful" — the same multiset of letters in each string (equal after sorting) — with as few operations as possible. One operation chooses a letter and two of the three strings, and removes all occurrences of that letter from both chosen strings.

## Answer

`solution.cpp` (C++20). Letters are independent. For a letter with counts (n_1, n_2, n_3), a string's final count is either its original count (never chosen for that letter) or 0 (chosen at least once), so a positive common final count exists only when n_1 = n_2 = n_3 already — 0 operations. Otherwise every string containing the letter must be zeroed; one operation zeroes two strings, so the cost is 1 when one or two strings contain the letter and 2 when all three do. Sum over the 26 letters.

Note: a first research pass mis-transcribed this page wholesale (N strings, emptying them all, and a fabricated sample 2); a verbatim re-read established the spec above, under which all three samples follow (sample 1: A costs 2, B and G cost 1 each, C and D are already equal — total 4, leaving all three strings equal to "CD").

## Verification

All three samples reproduced (4, 0, 3). 250 random tiny triples over a 3-letter alphabet match a BFS over operation sequences.

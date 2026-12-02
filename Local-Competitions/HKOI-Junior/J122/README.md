# J122 Hotel

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J122). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Tile an R × C hall with 1 × 2 dominoes (students), leaving exactly the given pillar cell uncovered, and letter the dominoes so that edge-adjacent dominoes carry different letters; print Impossible if no tiling exists. R, C ≤ 100.

## Answer

A tiling exists iff R·C is odd and the pillar lies on the majority colour ((r + c) even). Construction for R, C ≥ 3: the rows outside a 3-row band around the pillar are paired off with vertical dominoes; inside the band, the columns flanking a 3 × 3 window around the pillar are filled with 3 × 2 blocks of horizontal dominoes; the window itself — where the pillar necessarily sits on the window's majority colour, so it tiles — is finished by a tiny backtracking search. One-row and one-column halls split into even segments at the pillar and are tiled directly. Letters are then assigned greedily: a domino has at most 6 neighbours and 26 letters are available, so a free letter always exists (letters may repeat on non-adjacent dominoes).

Validation: verdicts match an exact-cover brute force on every board up to 5 × 5 with every pillar position, and outputs on random boards up to 99 × 99 pass a component checker (every maximal equal-letter region is exactly one domino). Nothing was submitted to the judge; solutions are written and tested locally only.

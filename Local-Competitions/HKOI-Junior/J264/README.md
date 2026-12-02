# J264 Shy Students

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J264). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Seat N = N1 + N2 + N3 + N4 students (N ≤ 4000) on a grid of at most 4000 × 4000 so that the occupied cells are connected and every student has at most as many occupied neighbours as their shyness (1–4), or report that it is impossible.

## Answer

A seating plan is a tree-like polyomino whose cell degrees must be majorised by the shyness multiset (sorted degrees ≤ sorted shyness). The degree sum Σ s_i ≥ 2(N − 1) is necessary. The program searches three construction families and accepts the first whose degree multiset fits: (B′) a spine path whose teeth sit only at internal columns of one fixed parity per side, so same-side teeth are never adjacent and every tooth is a leaf (this includes plain paths and alternating-teeth combs, and reaches degree-4 spine cells when both parities coincide); and (C) a chain of degree-4 hubs joined by degree-2 bridges, with leaves on the free arms and optional tail/dropped-leaf variants. Students are then assigned greedily, smallest sufficient shyness first.

Validation: all three samples behave as required, and an exhaustive check against every fixed polyomino for all 494 shyness multisets with N ≤ 8 agrees with the program's Possible/Impossible verdict in every case (the generalised teeth pattern was added after the first version missed exactly one case, (5, 1, 1, 1)). Nothing was submitted to the judge; solutions are written and tested locally only.

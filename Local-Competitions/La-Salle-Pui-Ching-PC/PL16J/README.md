# PL16J — Posters

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL16J). Time limit 1.000 s, memory 64 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

On an H × W bulletin board, Alex sticks his h_a × w_a poster first, then Bob tries to stick his h_b × w_b poster. No rotation; posters must lie inside the board; Bob's may touch Alex's but not cover it; placements are continuous (the sample's Plan B uses a 2.5 cm offset). Plan A: can Alex place his poster so that Bob still has room? Plan B: can Alex place his poster so that Bob has no room? Output Yes/No for each. If Alex's poster does not fit at all, both plans fail. All given dimensions are integers in [10, 150].

Samples: (20, 30; 15, 10; 10, 20) → Yes / Yes; (20, 30; 21, 10; 20, 30) → No / No; (50, 100; 30, 20; 30, 20) → Yes / No.

## Answer

`solution.cpp` (C++17). A rectangle disjoint from Alex's lies entirely in one of the four strips (left, right, top, bottom), so with Alex at (x, y) Bob fits iff x ≥ w_b (and H ≥ h_b), or W − x − w_a ≥ w_b (and H ≥ h_b), or y ≥ h_b (and W ≥ w_b), or H − y − h_a ≥ h_b (and W ≥ w_b).

- Plan A: push Alex flush against a side to maximise one strip: possible iff (H ≥ h_b and W − w_a ≥ w_b) or (W ≥ w_b and H − h_a ≥ h_b).
- Plan B: if Bob's poster does not fit the board at all, trivially Yes. Otherwise Alex must block both axes: some x with x < w_b and W − x − w_a < w_b exists iff W < w_a + 2 w_b, and some y with y < h_b and H − y − h_a < h_b exists iff H < h_a + 2 h_b; both must hold.

## Verification

All three samples reproduce. 400 random dimension tuples against a brute force over candidate placements for both posters (Bob's feasibility tested by direct rectangle-overlap checks at candidate positions): 0 mismatches.

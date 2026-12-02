# S264 Triangular Territories

Source: HKOI judge, Local Competitions — HKOI Senior (judge.hkoi.org/task/S264). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On a triangular grid of N rows, a flag at (u, v) claims the downward triangle of cells (i, j) with i ≥ u and v ≤ j ≤ v + (i − u); later flags overwrite earlier claims. Given budgets of at most A red and B blue flags, produce a placement sequence after which exactly X cells are red and Y are blue, or output −1 if impossible.

## Answer

Read in reverse (painting order), each cone paints exactly its still-unpainted cells. The construction rests on three facts, each verified below: the intersection of two cones is a cone (with an explicit apex formula); any count 0..T is the union of at most two cones, a pair with one cone on the left edge sufficing; and after any two-cone union is painted, any remaining count can be painted with at most two more cones, one of them on a grid edge. Case split: a single present colour needs a two-cone union (or one cone — forcing a triangular count — when its budget is 1). With A = B = 1 both counts come from two cones and their overlap cone, whose side ranges over exactly [max(0, s_r + s_b − N), min(s_r, s_b)]. With one budget equal to 1 and the other at least 2, either paint the many-colour union first, or the single cone first, or carve the single cone with at most two opposing cones placed inside it and paint the rest afterwards. With A, B ≥ 2, paint one colour as a two-cone union and the other in what remains.

Validation: all five samples are satisfied (the sequences differ from the printed ones, which the statement allows), and an exhaustive check against a BFS over all paintings for N ≤ 4 — 2,424 combinations of (A, B, X, Y) — confirms every output sequence simulates to the exact counts within budget and every −1 is genuinely infeasible; 120 random instances with N up to 40 also verify. Nothing was submitted to the judge; solutions are written and tested locally only.

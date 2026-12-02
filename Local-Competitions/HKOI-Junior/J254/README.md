# J254 Wandering Around the Garden

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J254). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On a 2 × N garden (N, T ≤ 10⁷) with at most two horizontal bush segments, starting from (1, 1), output a command — built from U/D/L/R moves and the doubling operation (C)r — that makes Robo take exactly T valid moves and first reach the target (G, N) on move T, or report Impossible. Shorter commands score more (≤ 320 characters for full marks).

## Answer

A valid walk exists iff no column has both cells blocked (two bush groups on different rows with overlapping ranges cut the garden), T is at least the shortest distance d, and T ≡ d (mod 2). Construction: waste the surplus (T − d)/2 moves as back-and-forth DU pairs at column 1 — always free and never the target, since N ≥ 3 — then follow a shortest path. The path is monotone in column with the fewest row switches, found by DP over the maximal column segments of constant blocked pattern (the row is forced wherever one row is blocked; switching is only useful inside block-free segments). Runs are compressed with the doubling grammar by binary recursion, O(log k) characters per run.

Validation: all three samples behave as required (sample 1's command differs from the printed one but expands to a valid 10-move walk), and 250 random small gardens agree with a BFS feasibility check, with every emitted command expanded and simulated. Nothing was submitted to the judge; solutions are written and tested locally only.

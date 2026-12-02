# S154 — Monster Arena

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S154). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A sonic wave entered an N × N arena (2 ≤ N ≤ 1000) from an edge, travelled in straight lines, was reflected by 45° mirrors (all of one orientation, "/" or "\"), and left; the cells it passed through are given as "#". Output a placement of mirrors consistent with the recorded path using the minimum number of monsters, or "Impossible".

## Answer

`solution.cpp` (C++20). A single "#" cell is feasible only in a corner, with the one mirror orientation that turns the wave back out. Otherwise the "#" cells must induce a connected subgraph of maximum degree 2. With two degree-1 cells it is a simple path: both endpoints must lie on the border, the traversal order is forced, every turn forces a mirror of one consistent orientation, and the entry and exit cells may each add a mirror — all entry/exit/orientation combinations are tried and the cheapest kept. A pure cycle can never work: with one mirror orientation the heading stays inside a monotone pair ({E, S} or {W, N} for "\", {E, N} or {S, W} for "/"), so the wave can never return to its entry cell; the solver still checks the cycle case by direct simulation and finds none. Branches, disconnected paths, and interior endpoints are impossible.

## Verification

Both judge samples reproduced (three "\" mirrors for the 5×5 sample; Impossible for the 2×2 block). Handcrafted cases verified: a "\" staircase, a "/" turn, a straight zero-mirror path, a single corner cell, an interior-endpoint path (Impossible), and a 4×4 ring (Impossible, per the heading-orbit argument).

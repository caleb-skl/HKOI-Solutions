# S161 — Military Training

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S161). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On an N × N grid (N up to 10^9), Robo repeatedly executes a command string of length K ≤ 2000 that rotates after each step (so the commands repeat cyclically), moving U/D/L/R until it first steps out of the grid. A dummy robot placed on one square is attacked once per time t ≥ 1 that Robo is on its square (time 0 does not count). Output the maximum possible number of attacks. The statement guarantees Robo's position at time K is not the start.

## Answer

`solution.cpp` (C++20). With o_s the displacement of the first s commands and D = o_K the per-period drift, the position at time t = qK + s is p0 + q·D + o_s. The guarantee says D ≠ (0, 0), so the walk drifts and exits. For each phase s, the first out-of-bounds period q follows from the two axis drifts in O(1); the global first exit is the minimum over phases (ties by smallest s). Each phase then visits an arithmetic progression of squares along the drift direction, for q in a computed interval (phase 0's interval starts at q = 1, excluding the time-0 visit). Visits to a single square come from phases on the same line parallel to D with the same residue of the drift-axis coordinate modulo D·D; on such a line each phase covers an interval of the line coordinate, and the answer is the maximum interval overlap, found by a sweep. O(K log K) overall.

## Verification

All 3 judge samples reproduced. 200 random small instances match direct step-by-step simulation (zero-drift strings, which the statement excludes, were skipped).

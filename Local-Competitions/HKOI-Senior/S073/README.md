# S073 — SOS

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S073). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N circular levels of M parts (bricks 'b', spaces 's', at least one space per level) can each be rotated at cost 1 per unit. Find the minimum total rotation so that some column is a space on every level.

## Answer

`solution.cpp` (C++20). For each target column c, level i costs the circular distance from c to its nearest 's'; sum over levels and minimise over c. Each level's distance-to-nearest-space array is computed in O(M) with two wrapped sweeps and accumulated into a global array; the minimum entry is the answer. O(N·M) time, O(M) memory.

## Verification

The sample gives 2. 200 random small tunnels match brute force over all target columns.

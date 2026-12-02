# M2204 Idle

Source: [HKOI Online Judge — M2204](https://judge.hkoi.org/task/M2204) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

A character cycles through a command string (U/D/L/R) on a toroidal N×M grid. Events at increasing times (TE ≤ 10¹⁸, Q ≤ 2×10⁵, total command length ≤ 5×10⁵): type 1 replaces the command string (restarted, effective from the next move); type 2 is a gift collected iff the character is at its cell at that time. Output the final position and total points.

Samples: a string change and one collected gift → `2 0` / 10; five gifts of which the first and last are collected → `2 0` / 17.

## Answer

[solution.cpp](solution.cpp). Between events, fast-forward the cyclic motion: finish the current pass, apply whole cycles via (cycles mod N) × (per-cycle displacement mod N) (and likewise for columns), then a partial pass — all from prefix displacements precomputed per string, tracking the offset within the current pass across gift events. Verified against step-by-step simulation on random small cases; both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

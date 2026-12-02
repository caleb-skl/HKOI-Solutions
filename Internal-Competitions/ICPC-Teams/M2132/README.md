# M2132 Core Area

Source: [HKOI Online Judge — M2132](https://judge.hkoi.org/task/M2132) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams). From 2021 Mini Competition III.

## Problem

N towers (1 ≤ N ≤ 10) stand at distinct integer points of a 10 × 10 grid; tower i covers the disc of integer radius r_i (1 ≤ r_i ≤ 5) around (x_i, y_i), and every disc lies entirely inside the grid. Find the area of the set of points covered by all N towers — the intersection of the discs. The answer is accepted with absolute error < 10⁻¹.

Samples: discs (3, 4, 2), (5, 6, 3) → 6.0386836; adding the configuration (5, 7, 3), (3, 3, 3), (7, 3, 3) → 1.1511410; discs (3, 4, 2), (5, 6, 3), (8, 4, 1) → 0.

## Answer

[solution.cpp](solution.cpp). Filed from the holding area, where it was solved on 29 Nov 2026 before this task's group placement was known; the statement was re-verified against the live page on 30 Nov 2026 (identical across six loads). The intersection of discs is integrated exactly by sweeping x and maintaining the common y-interval of the discs at that x (empty when any disc is missed), with breakpoints at every disc boundary and every pairwise circle intersection; validated there against fine grid integration, and re-checked here on all three samples and 12 random configurations.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M223D Drop the Package

Source: [HKOI Online Judge — M223D](https://judge.hkoi.org/task/M223D) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A package falls at column C past N boards; it reaches board i after t_1 + … + t_i seconds. Board i has a hole [L_i, R_i] and can be shifted horizontally at a cost of 1 energy per column moved; at each second at most one board can be moved by one column. The package passes board i only if the hole covers C at that moment. Output "Yes" and the minimum total energy, or "No". (1 ≤ N ≤ 10⁵, 1 ≤ C ≤ M ≤ 10⁹, 1 ≤ t_i ≤ 10⁹, 1 ≤ L_i ≤ R_i ≤ M.)

Samples: the statement's example (N = 4, C = 4, t = (1, 4, 2, 3), holes [4,5], [7,8], [3,6], [6,7]) → Yes, 5; a second instance with C = 5, t = (4, 2, 1, 1) → No.

## Answer

[solution.cpp](solution.cpp). Board i's cheapest feasible shift has size d_i = dist(C, [L_i, R_i]); any other feasible shift is larger, costs more energy and consumes more of the shared one-move-per-second budget, so an optimal schedule moves board i exactly d_i times. Those unit moves, board i's due by T_i = t_1 + … + t_i, are schedulable iff the cumulative condition Σ_{j≤i} d_j ≤ T_i holds for every i (earliest-deadline-first), and the minimum energy is Σ d_i. Note the statement's timing wording is loose; the cumulative reading — any board may be moved in any earlier second — is the one implemented, and both samples agree with it (under it, Sample 2 fails exactly because 8 moves are due before board 3 but only 7 seconds have elapsed). Verified on both samples and 120 random tiny instances against enumeration of all feasible shift vectors with an explicit earliest-deadline schedule simulation.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

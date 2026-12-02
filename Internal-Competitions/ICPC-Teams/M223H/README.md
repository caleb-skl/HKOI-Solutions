# M223H Hunger Game

Source: [HKOI Online Judge — M223H](https://judge.hkoi.org/task/M223H) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A circle is divided into N segments (N even, 1 ≤ N ≤ 5000). The player starts at segment 1 at time 0; each second he may move to an adjacent segment, move to the opposite segment (i ↔ i + N/2), or stay. Present j appears at segment loc_j at time T_j with value v_j and is collected iff the player is at loc_j at time T_j. Maximise the total collected value. (1 ≤ M ≤ 5000, 1 ≤ T_j ≤ 10⁹, 1 ≤ v_j ≤ 10⁴.)

Samples: (T, loc, v) = (1, 1, 2), (3, 3, 6) on N = 4 → 8; adding (1, 3, 8) and (2, 2, 4) → 12 (take the opposite jump to segment 3 at time 1, then step to segment 2).

## Answer

[solution.cpp](solution.cpp). On this graph the distance between segments at cyclic distance d is min(d, 1 + N/2 − d) — walk, or take one opposite jump and walk the rest (two jumps cancel). Presents sharing a time and segment are collected together, so their values are summed; sorting the merged presents by time, a DP over the last collected present (reachable from segment 1 at time 0, or from an earlier collected present within the time gap) gives the optimum in O(M²). The statement does not say whether simultaneous presents at one segment stack; summing is the natural reading of the collection rule and is what the solution implements. Verified on both samples and 300 random tiny instances against a per-second position DP.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

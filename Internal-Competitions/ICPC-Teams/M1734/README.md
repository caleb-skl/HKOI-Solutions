# M1734 Problem Selection

Source: [HKOI Online Judge — M1734](https://judge.hkoi.org/task/M1734) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given N ≤ 50 proposals, each of level T, E, M or H, count the M-subsets (M ≤ 13) that contain at least one proposal of every level. Sets are distinguished by proposal identity; no modulo.

Samples: TEMHH choosing 4 → 2; TTEEMHH choosing 4 → 8 and choosing 5 → 12; HHHHHHTEEM choosing 6 → 55; a set with no T at all → 0.

## Answer

[solution.cpp](solution.cpp). With level counts c_T, c_E, c_M, c_H, the answer is Σ C(c_T, a) C(c_E, b) C(c_M, c) C(c_H, d) over a, b, c, d ≥ 1 summing to M, using a Pascal triangle up to 50 (the count fits in 64 bits). Verified on all five samples and 80 random instances against subset enumeration.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

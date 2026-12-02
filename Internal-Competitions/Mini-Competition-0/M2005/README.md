# M2005 Corona and Office

Source: [HKOI Online Judge — M2005](https://judge.hkoi.org/task/M2005) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Employees sit at every integer lattice point. Corona travels a polyline of N ≤ 5 segments between integer points (coordinates within ±10⁴); every lattice point within Euclidean distance D ≤ 10⁴ of the path is infected. Count them.

Samples: one horizontal segment of length 7 with D = 2 → 48; a two-segment path with D = 5 → 318.

## Answer

[solution.cpp](solution.cpp). Row by row over the bounding box: each segment's capsule meets a row in a single interval (capsules are convex) — computed with doubles from the two end-discs and the side strip, snapped to integers, and the boundary fixed with an exact integer distance test (cross² ≤ D²·len² in __int128). Intervals are merged across segments and the integer counts summed. Verified against exact brute force over the bounding box on random small cases, including the 318 sample.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

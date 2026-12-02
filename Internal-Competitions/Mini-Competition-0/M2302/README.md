# M2302 Valentine LED Square

Source: [HKOI Online Judge — M2302](https://judge.hkoi.org/task/M2302) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Given N points (N ≤ 10⁵), find an axis-aligned square with every point on its border, or print `Impossible`. Output `x1 x2 y1 y2` for any valid square.

Samples: (7,6) (2,4) (4,0) → `2 8 0 6`; (2,6) (8,8) (10,2) (3,3) → Impossible.

## Answer

[solution.cpp](solution.cpp). If a solution exists, one exists with side D = max(bbox width, bbox height): when the width dominates, the left/right sides are forced to minX/maxX, and any point with interior X can only lie on a horizontal side of any covering square, pinning the bottom side to one of two candidate values (symmetrically when the height dominates). Each candidate is checked against all points in O(N). The single-point case (D = 0) takes a unit square at the point. Verified against exhaustive square search on random small point sets.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

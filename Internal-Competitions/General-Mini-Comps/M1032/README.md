# M1032 The Keep

Source: [HKOI Online Judge — M1032](https://judge.hkoi.org/task/M1032) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

n road segments are given by their endpoints. One road is obsolete; every other road (as a segment, not just its line) must pass through the keep, a single point. Print the keep's coordinates if exactly one such point exists; print `uncertain` if more than one such point exists, and `impossible` if none does. Coordinates are accepted within an absolute/relative error of 10^-6. (1 ≤ n ≤ 200,000; coordinates up to 10^9 in absolute value.)

Samples: segments (0,0)-(1,1), (1,0)-(0,1), (2,0)-(-1,1) → `0.50 0.50` (all three pass through it). Segments (0,0)-(0,1), (0,0)-(1,0), (1,0)-(0,1) → `uncertain` (dropping each road in turn leaves a different keep). Three parallel vertical segments x = 0, 1, 2 → `impossible`.

Note the wording: the first sample has all three roads passing through the keep, so "one road is obsolete" must be read as *at most one* road may fail to pass through the keep — the solution finds all points lying on at least n − 1 of the segments.

## Answer

[solution.cpp](solution.cpp). For n ≥ 3, a valid keep lies on at least two of the first three segments, so it belongs to one of their three pairwise intersections — each of which is empty, a single point, or, for collinear overlapping segments, a whole segment O. Point candidates are tested against all segments. For an overlap O, every other segment meets O in the empty set, one point, or a sub-segment, and the failure count on O decomposes as C + A(p) + P − m(p) (segments disjoint from O; collinear-overlap segments not covering p; segments touching O in exactly one point; how many of those touch at p), so a sweep over the interval endpoints finds whether a whole stretch of O is valid (→ `uncertain`) or only isolated points are. All geometry is exact: candidate points are kept in homogeneous integer coordinates from the line coefficients and manipulated with `__int128` arithmetic, so collinearity and containment decisions never depend on floating-point tolerance. The cases n = 1 (always `uncertain`) and n = 2 (the valid set is the union of the two segments) are handled directly. Verified against an independent exact brute force (Python `Fraction` arithmetic, all-pairs candidates with overlap cell analysis) on 400 random small instances including point segments and collinear overlaps (0 mismatches); all three samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

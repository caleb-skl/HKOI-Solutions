# M0653 Rectangles

Source: [HKOI Online Judge — M0653](https://judge.hkoi.org/task/M0653) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Given N axis-parallel rectangles (0 ≤ N ≤ 1000), each by the two ends of one diagonal (coordinates 0–32767, corners not necessarily in order), print the total area covered by their union, overlapping regions counted once. N = 0 gives 0.

Sample: rectangles (20,5)-(0,15), (37,26)-(14,9), (20040,2)-(20050,18), (17,22)-(33,15) → `715`.

## Answer

[solution.cpp](solution.cpp). Coordinate compression on x: between consecutive distinct x-coordinates, the set of covering rectangles is constant, so for each x-slab merge their y-intervals and accumulate width × covered height. Degenerate (zero-width or zero-height) rectangles are dropped; the area is accumulated in 64-bit. Verified on 60 random small instances against unit-cell counting; the sample reproduces (200 + 391 − 36 overlap + 160, the fourth rectangle lying inside the second).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M0421 Two Towers

Source: [HKOI Online Judge — M0421](https://judge.hkoi.org/task/M0421) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

An N×N map (1 ≤ N ≤ 1,000) of suitable (0) and unsuitable (1) cells. Place two axis-aligned squares of suitable cells so that no cell of one touches any cell of the other, not even at a corner, and maximise the sum of the two squares' areas. Print that maximum (a placement is guaranteed to exist).

Sample: the 6×6 map with blocked cells (2,1), (6,3), (6,6) → `17` (a 4×4 square plus a 1×1 square).

## Answer

[solution.cpp](solution.cpp). Non-touching means the squares' Chebyshev distance is at least 2, so their row ranges or their column ranges are separated by a gap of at least 2 and a straight dividing line through the gap separates them. Compute the largest all-0 square with each bottom-right corner and each top-left corner (standard DP), take prefix/suffix maxima over rows and columns, and maximise (best size on one side)² + (best size on the other side)² over all horizontal and vertical separators. O(N²). Verified against an all-pairs brute force on 30 random small maps; the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

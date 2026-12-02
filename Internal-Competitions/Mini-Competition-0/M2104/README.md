# M2104 Social Distancing and Lockdown Countdown

Source: [HKOI Online Judge — M2104](https://judge.hkoi.org/task/M2104) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Count the rectangles (any orientation) whose four vertices are among N ≤ 2500 given points.

Sample: 10 points forming a square, a diamond and a tilted rectangle → 3.

## Answer

[solution.cpp](solution.cpp). Two point pairs are the diagonals of one rectangle iff they share the same midpoint and length: group all pairs by (doubled midpoint, squared length) and add C(g, 2) per group. Zero-length pairs are skipped. Verified against a 4-subset brute force — note the naive sorted-distance test is NOT a valid rectangle check (it accepts (1,5), (3,1), (1,0), (5,2) with distances 5, 5, 20, 20, 25, 25, whose equal pairs share a vertex); the brute force uses the diagonal-midpoint test.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

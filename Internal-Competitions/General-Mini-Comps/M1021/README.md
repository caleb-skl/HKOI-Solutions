# M1021 Elgnatcer

Source: [HKOI Online Judge — M1021](https://judge.hkoi.org/task/M1021) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

A 2×N rectangle is tiled with rectangles of size 1×2, 2×1 and 2×2; such a tiling is an "identifier". Two identifiers that can be transformed into each other by rotation (the figures show a 180° rotation in the plane) are considered the same. Given N, print the number of distinct identifiers modulo 2011. (3 ≤ N ≤ 50,000.)

Sample: N = 4 → `8`.

## Answer

[solution.cpp](solution.cpp). By Burnside's lemma the answer is (f(N) + g(N)) / 2, where f counts all tilings and g counts the tilings invariant under 180° rotation. The raw tilings satisfy f(0) = f(1) = 1 and f(n) = f(n−1) + 2f(n−2) (leftmost column: a vertical domino, a 2×2 square, or a pair of horizontal dominoes). The invariant tilings are built from both ends at once — vertical dominoes at both ends leave g(n−2); a square or a horizontal pair at both ends leaves g(n−4) — with g(0) = 1, g(1) = 1, g(2) = 3, g(3) = 1 counted directly. For N = 4: (11 + 5)/2 = 8. The halving is done exactly by computing f and g modulo 2·2011 = 4022 first. Verified against exhaustive tiling enumeration with rotation classes for all n ≤ 8 (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

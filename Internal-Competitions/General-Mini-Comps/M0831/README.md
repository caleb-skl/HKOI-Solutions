# M0831 Plastic Chain

Source: [HKOI Online Judge — M0831](https://judge.hkoi.org/task/M0831) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB.

## Problem

N plastics are scattered on the floor at integer coordinates. A robot moving along one straight line collects every plastic on that line. Print the maximum number of plastics collectable. Input: N, then N lines of xᵢ yᵢ (N ≤ 2,000; 0 ≤ xᵢ, yᵢ ≤ 32,767).

Sample: points (1,1), (1,2), (1,3), (2,1), (2,3) → `3` (the line x = 1).

## Answer

[solution.cpp](solution.cpp). This is the maximum number of collinear points. For each point, group the vectors to all other points by reduced direction (divided by gcd, sign normalised); the largest group plus the point itself is the best line through it. The statement does not say the points are distinct; duplicates of the anchor point lie on every line through it and are counted separately. O(N² log N). Verified against brute force over all lines through point pairs on 60 random instances including duplicate points (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M1022 Photo

Source: [HKOI Online Judge — M1022](https://judge.hkoi.org/task/M1022) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

N distinct points are given in the plane. A rectangular photo of width W and height H, sides parallel to the axes, must have all four corners among the given points. Print the number of ways to place the photo. Input: N; then W H; then N lines of x_i y_i. (4 ≤ N ≤ 100,000; 1 ≤ W, H ≤ 10^9; |x_i|, |y_i| ≤ 10^9.)

Sample: W = 3, H = 4 with points (0,0), (3,0), (0,4), (3,4), (6,4), (6,8), (3,8), (10,10) → `2` (the rectangles with bottom-left corners (0,0) and (3,4)).

## Answer

[solution.cpp](solution.cpp). Put the points in a hash set; each point taken as the bottom-left corner determines the other three corners (x+W, y), (x, y+H), (x+W, y+H), so the count is O(N) on average. Since W, H ≥ 1, every placement is counted exactly once. Verified against an O(N²) brute force on 100 random point sets (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

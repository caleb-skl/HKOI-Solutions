# M1834 Sweet Candies

Source: [HKOI Online Judge — M1834](https://judge.hkoi.org/task/M1834) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

An N × N matrix is defined by B[i][j] = a_{(i+j) mod N} (0-based). Answer Q ≤ 10⁵ rectangle-sum queries, with N ≤ 10⁵ and a_i ≤ 10⁹.

Sample: a = 1 2 4; the whole 3×3 sums to 21, and the two cells (0,2), (1,2) sum to 5.

## Answer

[solution.cpp](solution.cpp). Cells with equal i + j = s form one anti-diagonal whose length is a trapezoid function of s (rising, flat, falling), so a query is a weighted sum of a_{s mod N} over s ∈ [x1+y1, x2+y2] with weights affine in s on each of three segments. Prefix sums of a_{s mod N} and of s · a_{s mod N} over [0, 2N] answer each segment in O(1). Answers reach 10¹⁹, beyond int64, so everything is computed in __int128 and printed as a decimal string. Verified on the sample, 120 random instances against explicit matrix sums, and the full-size whole-matrix case (exactly 10¹⁹).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

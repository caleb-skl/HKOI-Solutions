# M24BI Ideal Triples

Source: [HKOI Online Judge — M24BI](https://judge.hkoi.org/task/M24BI) · Standard I/O · Time limit 2.500 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

N distinct points (3 ≤ N ≤ 3000, coordinates in [−10⁹, 10⁹]) are given. Two points see each other if no other point lies on the segment joining them. Count the triples (i, j, k), i < j < k, that are homogeneous: either all three pairs see each other, or no pair sees each other. The answer can exceed 2³¹ (up to C(3000, 3)).

Samples: (1,5), (2,5), (3,5), (3,−3), (2,1) → 5; a 6-point sample → 12; a 7-point sample → 30.

## Answer

[solution.cpp](solution.cpp). A pair is blocked (non-seeing) only inside a collinear group. For each point p, grouping the other points by reduced direction gives degB(p), the number of blocked partners of p: on each line through p, every point except the nearest on each occupied side is a blocked partner. Writing T_k for the number of triples with exactly k blocked pairs, B for the total number of blocked pairs, S2 = Σ_p C(degB(p), 2) and W = Σ_p C(degV(p), 2) with degV(p) = N−1−degB(p), the four moment identities T_0+T_1+T_2+T_3 = C(N,3), T_1+2T_2+3T_3 = B(N−2), T_2+3T_3 = S2 and 3T_0+T_1 = W solve to answer = (W − B(N−2) + 2·S2) / 3 — the unknown T_3 (which includes non-collinear pairwise-blocked triples, e.g. the three sides of a triangle each blocked by a fourth point) cancels, so no triangle enumeration is needed. degB is computed in O(N² log N); 64-bit throughout. Verified on all three samples and 200 random small point sets against a per-triple brute force.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

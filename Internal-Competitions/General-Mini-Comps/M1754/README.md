# M1754 Address Shortening

Source: [HKOI Online Judge — M1754](https://judge.hkoi.org/task/M1754) · Standard I/O, constructive, 1.0 s, 256 MB.

## Problem

N landmarks have addresses of length M (integer coordinates in [0, 1000]). Rewrite them with a common length L′ ≤ L (new coordinates any integers in [0, 10^9]) so that all pairwise Manhattan distances are preserved exactly. Subtasks: N = 7, M = 20000, L = 5100 or 2550; N = 11, M = 10000, L = 2100 or 1050.

## Sample

Three landmarks in dimension 5 with pairwise distances 6, 5, 5 can be rewritten in dimension 3, e.g. (3, 4, 500003), (1, 1, 500002), (2, 2, 500005).

## Answer

[solution.cpp](solution.cpp) — Cut decomposition. For one original coordinate with values v_i, |v_i − v_j| equals the sum, over each gap g between consecutive distinct values, of g times the indicator that the cut {i : v_i > t} separates i from j. Accumulating these weights over all M coordinates and over canonical cut masks (complemented so bit 0 is 0) yields at most 2^{N−1} − 1 distinct cuts — at most 1023 for N = 11 (≤ 1050) and 63 for N = 7. Each distinct cut becomes one new coordinate: the accumulated weight for landmarks inside the cut, 0 outside. Every pairwise distance is then exactly the sum over cuts of the weights of the cuts separating the pair, which equals the original distance. Verified on the sample and on 120 random instances by recomputing all pairwise distances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M2105 Social Distancing and Compulsory Testing

Source: [HKOI Online Judge — M2105](https://judge.hkoi.org/task/M2105) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Find the K-th largest average (density) over all subarrays of P (N ≤ 2×10⁵, P_i ≥ 1), to 10⁻⁶ error.

Sample: P = 1 2 3, K = 3 → 2.0000000000.

## Answer

[solution.cpp](solution.cpp). Binary search X (60 iterations): the number of subarrays with average ≥ X equals the number of prefix-sum pairs S_i ≤ S_j (i < j) for P − X, counted in O(N log N) with coordinate compression and a Fenwick tree; the count is monotone in X, and the K-th largest average is where it crosses K. (50 iterations leave a ~10⁻⁶-wide interval over [0, 10⁹] — too coarse; 60 are needed.) Verified against enumerated subarray averages on random small cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

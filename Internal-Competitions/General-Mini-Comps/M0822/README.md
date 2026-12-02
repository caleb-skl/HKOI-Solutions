# M0822 Diamond Chain II

Source: [HKOI Online Judge — M0822](https://judge.hkoi.org/task/M0822) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB.

## Problem

A chain of N diamonds has values v₁..v_N (−1000 ≤ vᵢ ≤ 1000). Remove zero or more diamonds and keep two remaining contiguous chains so as to maximise the sum of their values; removing everything counts as sum 0. Print the maximum sum V. (1 ≤ N ≤ 200,000.)

Sample: N = 12, values −8 5 10 −2 6 3 −7 −2 3 5 −10 2 → `30` (chains 5 10 −2 6 3 = 22 and 3 5 = 8).

## Answer

[solution.cpp](solution.cpp). The two kept chains are two non-overlapping non-empty subarrays (the statement does not say "disjoint" in so many words, but the sample forces that reading: 22 + 8 = 30). Any two disjoint subarrays are separated by some split point, so compute the best subarray sum on each side of every split with two Kadane passes and maximise the sum of the two sides; the answer is floored at 0 (remove everything). Verified against brute force over all subarray pairs on 100 random instances (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

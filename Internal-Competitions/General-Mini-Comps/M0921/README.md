# M0921 Range Maximum Query

Source: [HKOI Online Judge — M0921](https://judge.hkoi.org/task/M0921) · Standard I/O · Time limit 1.000 s · Memory limit 32 MB.

## Problem

Given a sequence A of n integers, answer m queries (a, b): print the maximum of A[a..b] (1-based, inclusive), one answer per line. Input: n m; the n integers; then m lines of a b. (1 ≤ n ≤ 1,000,000; 1 ≤ m ≤ 10,000.)

Sample: A = 1 10 2 5 4 3 2 7 20 1 with queries (1, 10), (2, 2), (3, 5) → `20`, `10`, `5`.

## Answer

[solution.cpp](solution.cpp). An iterative segment tree over 2n integers answers each query in O(log n). A sparse table would be faster per query but needs ~80 MB for n = 10^6, over the 32 MB limit; with only 10^4 queries the segment tree is comfortably fast. Verified against naive range scans on 50 random instances (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# J172 Card Game

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J172). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Arrange the numbers 1…N (N ≤ 10⁵) in a permutation so that the maximum of the longest strictly increasing subsequence length and the longest strictly decreasing subsequence length is exactly K, or report that it is impossible.

## Answer

By the Erdős–Szekeres theorem, any permutation with longest increasing and longest decreasing subsequences at most K has N ≤ K², so K² < N is impossible. Otherwise, split 1…N into consecutive groups of size at most K and output each group in decreasing order. An increasing subsequence takes at most one element from each group, so the LIS length is the number of groups, ⌈N/K⌉ ≤ K; a decreasing subsequence lies inside a single group, so the LDS length is the largest group size, at most K — and exactly K whenever N > K (for N = K the single decreasing group gives LDS = N = K). Hence the maximum is exactly K.

Validation: for every N ≤ 60 and every 1 ≤ K ≤ N, the output was checked to be a permutation with max(LIS, LDS) = K when K² ≥ N and "Impossible" otherwise; all four samples are consistent. Nothing was submitted to the judge; solutions are written and tested locally only.

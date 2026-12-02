# S121 — Infinite Coding

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S121). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A circular day of N sessions has weights w_i; some sessions are Coding. Moving a session costs its weight; find the minimum cost to make the Coding sessions contiguous.

## Answer

`solution.cpp` (C++20). The cost model is the one the page's worked example and samples pin down: unmoved sessions keep their circular order, so the kept sessions form a circular arc A; the cost is the Coding weights outside A plus the non-Coding weights inside A. (The alternative fixed-window reading contradicts Sample 2 — it gives 12 where the page prints 6.) Hence the answer is totalCoding − max(0, maximum arc gain), with position i contributing +w_i if Coding and −w_i otherwise. The maximum subarray sum on a circle (arcs of length ≤ N) is computed in O(N) with prefix sums and a monotone deque; input is read with a fast scanner for N up to 10^7.

## Verification

Both samples reproduced (1 and 6). 300 random small cases match brute force over all circular arcs. An N = 10^7 case runs in about 1.1 s.

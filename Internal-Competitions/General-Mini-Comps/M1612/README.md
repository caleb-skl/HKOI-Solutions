# M1612 Buying Candies

Source: [HKOI Online Judge — M1612](https://judge.hkoi.org/task/M1612) · Standard I/O.

## Problem

There are N ≤ 10^5 types of candy, each with 10^9 pieces in stock. The j-th piece of type i gives happiness v_i − d_i(j − 1) (v_i, d_i ≤ 10^9, both non-negative). Each piece costs $1 and the budget is M ≤ 10^9 pieces. Maximise the total happiness (buying a negative-happiness piece is never forced: you may buy fewer than M pieces).

## Answer

[solution.cpp](solution.cpp). Binary search the threshold T: the number of pieces with marginal happiness > T is computable per type in O(1) (for d_i > 0 it is ⌊(v_i − T − 1)/d_i⌋ + 1 when v_i > T; a d_i = 0 type with v_i > T makes the count infinite, pushing T up). Take the smallest T ≥ 0 whose count is at most M; the answer is the sum of all marginals > T plus (M − count)·T for the pieces taken exactly at the threshold — or, if even T = 0 gives count ≤ M, just the sum of all positive marginals. All arithmetic is done in __int128.

Validated against a heap-based greedy simulation on 200 small random cases (0 mismatches). Samples: `5 2 / 2 3 4 5 6 / 1 2 3 4 5` → 11; with M = 4 and d = `1 2 3 1 5` → 19.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

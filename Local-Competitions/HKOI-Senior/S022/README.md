# S022 — Addition

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S022). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Merging two numbers costs their sum (one second per unit). Given N numbers (1 ≤ N ≤ 8000, each 1–10000), find the minimum total cost of merging them all into one.

## Answer

`solution.cpp` (C++20). Huffman's greedy — always merge the two smallest — implemented with two queues (the sorted input and the merged results, both non-decreasing) in O(N log N). N = 1 costs 0.

## Verification

The sample (14) and the statement's worked illustration are reproduced. 80 random small inputs match an exhaustive search over all merge orders.

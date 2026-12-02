# M1523 The Migration

Source: [HKOI Online Judge — M1523](https://judge.hkoi.org/task/M1523) · Standard I/O.

## Problem

Villager i lives at position p_i and must move exactly d_i to the left or right, ending at p_i − d_i or p_i + d_i. After everyone has moved, the spread is the distance between the leftmost and rightmost villagers. Find the minimum possible spread. (N ≤ 10^5, p_i, d_i ≤ 10^9.)

## Answer

[solution.cpp](solution.cpp). An optimal interval can be taken with both endpoints on chosen positions, so the problem is: find the shortest interval covering at least one of the two candidate points of every villager. Sort all 2N candidate points and sweep a sliding window, maintaining for each villager how many of their points lie inside; whenever all N villagers are covered, record the window length and shrink from the left. O(N log N).

Validated against brute force over all 2^N choice combinations on 300 random small instances (0 mismatches). Samples: → 8 and → 6.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

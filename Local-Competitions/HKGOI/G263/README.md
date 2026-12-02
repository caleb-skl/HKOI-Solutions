# G263 — Screws

Source: HKGOI, Local Competitions (https://judge.hkoi.org/task/G263). 2026 HKOI Heat Event (Senior). Time limit 1.000 s, memory 1024 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N screws in a row (N ≤ 10^6), screw i has size D[i]. A driver of size y tightens a screw of size x iff |y − x| ≤ K. Drivers can be switched at any time; each switch costs 1 minute and the first driver is free. Output the minimum total time to tighten all the screws.

## Answer

`solution.cpp` (C++20). The screws tightened between two switches form a contiguous group sharing one driver size y, which exists iff max − min ≤ 2K inside the group. Segment feasibility is hereditary, so the greedy that extends each group as far right as possible uses the fewest groups; the answer is groups − 1. O(N) time, O(1) extra memory.

## Verification

All four samples reproduced (3, 0, 2, 2). 300 random small instances match a brute-force DP over all partitions.

# S133 — TB

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S133). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Choose one antibiotic from each of N groups (M choices per group, each with curing effect x and side effect y) to minimise the risk index (max y chosen)/(sum of x chosen). N, M ≤ 2000; answer within 10^-6.

## Answer

`solution.cpp` (C++20). For a bound v let S(v) be the sum over groups of the group's maximum x among items with y ≤ v. Any selection with maximum y = v has sum ≤ S(v), so the optimum is min over feasible v of v/S(v). Sorting all N·M items by y and sweeping v upward while maintaining each group's current maximum x evaluates every candidate in O(NM log NM).

## Verification

Both judge samples reproduced (0.250000, 0.125000). 200 random small cases match brute-force enumeration of all combinations.

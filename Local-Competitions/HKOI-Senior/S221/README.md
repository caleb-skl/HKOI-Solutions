# S221 — Hotel Rankings

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S221). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N hotels have existing ratings; a hotel's total is the sum of its rating scores (each between 1 and K). A hotel's rank is 1 + the number of hotels with a strictly greater total (ties share a rank). You may add any number of new ratings (each names a hotel and a score in [1, K]). Given target ranks R'_1..R'_N, output the minimum number of additional ratings that makes the ranks exactly the targets.

## Answer

`solution.cpp` (C++20). Group hotels by target rank: within a group the final totals must be equal, and group totals must strictly decrease as rank increases. Raising a hotel by d > 0 costs ceil(d/K) ratings. Process the groups from the lowest rank upward, giving each group the smallest feasible common total: max(its own maximum current total, the group below's total + 1). This greedy is optimal because each group's cost is nondecreasing in its final total, and a smaller total only relaxes the constraint on the group above. A target whose rank values are inconsistent with its group sizes (e.g. a rank-2 group immediately after a 2-way tie at rank 1) is unachievable; the program outputs −1 for such input (the judge data is expected to always give an achievable ranking).

## Verification

All 4 judge samples reproduced (2, 1, 0, 4). Validated against an exhaustive brute force (search over group totals) on 300 random small instances — 0 mismatches.

# S222 — Gathering

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S222). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N friends live at houses A_1..A_N on a street of houses 1..L. Choose exactly K friends and a destination house x. The invited friends walk to x one by one in ascending index order; while walking, at each step a friend shouts the IDs of all invited friends strictly ahead of them in the direction of travel (friends who already walked are at x; friends still waiting are at home). Minimise the total number of shouts.

## Answer

`solution.cpp` (C++20). The index order turns out to be irrelevant: for an invited pair at positions a ≤ b, the shouts involving that pair — during the earlier walker's walk (the other is still at home) plus during the later walker's walk (the other is already at x) — always add to max(x, b) − min(x, a) = (b − a) + dist(x, [a, b]), whichever of them walks first. So the total is a sum of pair costs over the invited set. For fixed x this pair cost is separable, and an optimal invited set can be taken contiguous in position-sorted order. The solver sorts the positions, slides a window of K consecutive friends, and for each window computes the pair-gap part from prefix sums and minimises the x-dependent part — a convex piecewise-linear function of x whose breakpoints are the window positions — by binary search on its slope. O(N log N) overall; 128-bit integers are used because the answer can exceed 64 bits intermediate ranges.

## Verification

The pair-cost identity was checked against a direct step-by-step simulation of the walking process on 2,000 random small cases, and contiguity of the optimal set against brute force on 3,000 random small cases — no mismatches. The solver reproduces all 3 judge samples (1, 6, 27) and matches a full brute force (all subsets × all x) on 400 random small instances. N = 100,000 runs in ~0.07 s.

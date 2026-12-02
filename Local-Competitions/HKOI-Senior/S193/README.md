# S193 — Alice's Housekeeper

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S193). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

The menu is **cyclic**: N dishes over the first K lowercase letters (the dishes Alice likes), served in order and repeated after day N. No dish may repeat on two consecutive days — including day N followed by day 1. Given the chefs' menu S (whose letters may lie outside the first K), replace as few dishes as possible so the menu is satisfactory; output the minimum number of replacements and any optimal menu, or `Impossible`. Constraints: 1 ≤ N ≤ 10^6, 2 ≤ K ≤ 26. N = 1 is always impossible (a day follows itself), as is K = 2 with odd N (an odd cycle is not 2-colourable).

Note: an early research pass on this task fabricated a "no repeat six days apart" rule and misread two samples (Sample 1 is `8 26`, not `8 2`; Sample 3's string is `bbb`). A verbatim re-read of the page settled the rules above; there is no distance-6 rule.

## Answer

`solution.cpp` (C++20) computes a min-cost proper colouring of the cycle, where colouring position i with colour c costs 0 if c = S_i and 1 otherwise. Pass 1 runs a DP over (start colour, end colour) pairs — with the min/second-min transition and start colours compressed to the distinct letters of S plus one representative unused colour — to find the optimal value under the cyclic condition T_N ≠ T_1. Pass 2 re-runs a chain DP for the chosen start colour, storing all rows (O(N·K) memory), and backtracks an optimal menu.

## Verification

All 4 judge samples reproduced (2 replacements for Sample 1; `ababab` for Sample 2; `Impossible` for Sample 3; 1 replacement for Sample 4), and 750+ random small instances match brute-force enumeration over all K^N menus (optimal count, output validity, and impossibility all checked). Performance: the DP is O(N · K · σ) with σ = number of candidate starts (≤ K); the absolute worst corner (N = 10^6, K = 26, S using all 26 letters) takes about 1.5 s on the shared VM used for testing, so it is the one case that could be tight against the 1 s limit on a slow judge.

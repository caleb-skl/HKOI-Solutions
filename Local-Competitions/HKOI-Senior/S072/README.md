# S072 — Partners

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S072). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Member m needs skill m; member i provides skill a_i. Find the largest group in which every member's needed skill is provided by someone in the group (0 if none).

## Answer

`solution.cpp` (C++20). Peel members whose needed skill is provided by nobody remaining — in-degree-0 elimination on the functional graph i → a_i. Anyone peeled can belong to no valid group, and the survivors (exactly the nodes on directed cycles) form a valid group themselves, so the survivor count is the answer. O(N).

## Verification

Both samples reproduced (2 and 4). 200 random instances (including a_i = N+1, a skill nobody needs) match brute-force search over all subsets.

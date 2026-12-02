# NP2411 — 決鬥 (duel)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2411). Time limit 1.000 s, memory 512 MB. File I/O: read from duel.in, write to duel.out. (The problem statement is © China Computer Federation.)

## Problem

There are n ≤ 10⁵ monsters; monster i has attack and defence both equal to r_i. Each round, a surviving monster i attacks a different surviving monster j: if r_i ≤ r_j nothing happens, otherwise j leaves the game. Each monster attacks at most once, and the game ends when every surviving monster has attacked. Choose the attack order to minimise the number of survivors.

Samples: [1, 2, 3, 1, 2] → 2; eight 136s and two 2417s → 8.

## Answer

`solution.cpp` (C++17). A kill assignment is a matching between attackers and victims with r_attacker > r_victim (each monster attacks at most once, each victim dies once). Such a matching decomposes into chains of strictly increasing r, and every chain can be ordered in time (perform the kills from the smallest victim upward, so each attacker is still alive when it strikes); conversely every game induces such a matching. So the maximum number of kills is the maximum bipartite matching for the threshold relation, found greedily: process victims in increasing r and give each the smallest still-unused attacker with r strictly greater (a multiset + upper_bound), O(n log n). The answer is n − kills.

## Verification

Both samples reproduce (2, 8). 120 random instances (n ≤ 8, r_i ≤ 4) against a BFS over the full game state (alive set × attacked set): 0 mismatches.

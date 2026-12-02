# M2136 Guardian

Source: [HKOI Online Judge — M2136](https://judge.hkoi.org/task/M2136) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

N witches (1 ≤ N ≤ 16) must all be fought in an order you choose. Witch i has strength S_i and after-effect E_i (1 ≤ S_i, E_i ≤ 10⁹), and M is given (1 ≤ M ≤ 10⁹). The first witch x costs S_x % M; witch x fought in position j ≥ 2 immediately after witch y costs (j × S_x × E_y) % M. Find the minimum total energy.

Samples: three instances (N = 3, M = 11; N = 4, M = 12; N = 5, M = 72) all give 12.

## Answer

[solution.cpp](solution.cpp). Held-Karp DP over subsets: dp[mask][last] = minimum total for fighting exactly the witches in mask with `last` fought most recently (in position |mask|); extending by witch x adds ((|mask| + 1) × S_x × E_last) % M. The product reaches 16 × 10⁹ × 10⁹, which overflows 64 bits, so it is evaluated in __int128 before the modulo. Verified on all three samples and 200 random small instances against permutation brute force.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

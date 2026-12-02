# M223K Killing Balloons

Source: [HKOI Online Judge — M223K](https://judge.hkoi.org/task/M223K) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Over N rounds (1 ≤ N ≤ 5×10⁵), A_i balloons pass in round i. At the start of a round you may plant a tree, which kills the next B balloons that pass and then vanishes; planting a new tree replaces a living one, and after planting in round x the ability is next usable in round x + T. Balloons passing with no tree leak. Find the minimum possible number of leaked balloons. (1 ≤ B ≤ 10⁹, 1 ≤ T ≤ 5×10⁵, 1 ≤ A_i ≤ 10⁹.)

Samples: N = 5, B = 5, T = 3, A = 1 2 3 4 5 → 5; N = 5, B = 10, T = 3, A = 2 3 4 2 11 → 2.

## Answer

[solution.cpp](solution.cpp). A tree planted in round s serves until the next tree is planted in round j (necessarily j ≥ s + T), killing exactly min(B, A_s + … + A_{j−1}) balloons — so with prefix sums pref and dp[i] = the most balloons killable in rounds i..N when a plant is allowed in round i, dp[i] = max(dp[i+1], max over j of min(B, pref[j] − pref[i]) + dp[j]). Splitting the inner maximum where pref[j] crosses pref[i] + B turns it into two range maxima (of pref[j] + dp[j] and of dp[j]), maintained in a segment tree as i decreases; the answer is the total minus dp[1]. Note that replacing a still-living tree can be optimal — it pre-empts a mid-round death that would leak the rest of that round — and this DP allows it; a simpler "always let the tree die first" model was implemented, found wrong against brute force, and discarded. Verified on both samples, 300 random tiny cases against an exact (round, cooldown, capacity) state DP, and 60 medium cases against the O(N²) form of the same DP.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

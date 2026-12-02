# M1031 Camping

Source: [HKOI Online Judge — M1031](https://judge.hkoi.org/task/M1031) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

There are N categories with M items each; item j of category i has usefulness u_{i,j}. Choose exactly one item from each category. There are K combinations; combination j lists k_j pairs (category, item) and pays a bonus v_j if every listed pair is among the chosen items. Print the maximum total usefulness (chosen items plus earned bonuses). Input: N M; then N lines of M integers; then K; then K lines, each `k_j v_j` followed by k_j pairs `c i`. (1 ≤ N, M ≤ 500; 1 ≤ K ≤ 10; 1 ≤ k_j ≤ 10; u and v up to 10^6.)

Sample: the 3×4 instance in the statement → `41` (items 3, 2, 4 give 4 + 9 + 8, plus the 20 bonus for the second combination).

## Answer

[solution.cpp](solution.cpp). Since K ≤ 10, enumerate all 2^K subsets S of bonuses to insist on. If the pairs required by S are consistent (no category forced to two different items), the best completion takes the forced items and the per-category maximum everywhere else, scoring base(S) + Σ_{j∈S} v_j. Every achievable choice is scored at least its true value at S = the set of bonuses it achieves, and every S describes a real choice achieving at least the bonuses in S (all v_j ≥ 0), so the maximum over S is the optimum. Verified against full enumeration on 100 random small instances (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

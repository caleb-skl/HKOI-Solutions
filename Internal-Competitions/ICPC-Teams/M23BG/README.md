# M23BG Generating Function

Source: [HKOI Online Judge — M23BG](https://judge.hkoi.org/task/M23BG) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given a string S and K strings T_1..T_K (1 ≤ |S|, |T_i| ≤ 2×10⁵, 1 ≤ K ≤ 20, lowercase letters), W is built by repeatedly appending one of the T_i (unlimited reuse). Find the minimum number of appends that makes S a subsequence of W, or −1 if impossible.

Samples: S = abcde with {cba, cd, ele} → 4 (e.g. cba+cba+cd+ele); S = aaaa with {bc, de} → −1.

## Answer

[solution.cpp](solution.cpp). The state is the matched prefix length p of S; appending T_i advances p deterministically to f_i(p) by scanning T_i greedily, and each f_i is monotone in p. The greedy choice — always append a string with maximal advance — is optimal: if an optimal first append reaches q* ≤ q = max_i f_i(p), monotonicity lets any continuation from q* be replayed from q without finishing later. If no string advances the match, the needed character occurs in no T_i and the answer is −1. Each f_i(p) is evaluated with per-character occurrence lists and binary search; since every candidate advance is at most the chosen one, the total work is O(K·|S| log |T|). Verified on both samples and 300 random small instances against a BFS over match positions.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

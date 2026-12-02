# M23BI Ice Cream Machine

Source: [HKOI Online Judge — M23BI](https://judge.hkoi.org/task/M23BI) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

There are N positions (2 ≤ N ≤ 10⁵) and M waves (1 ≤ M ≤ 2×10⁵); wave i launches ice cream from all positions in [L_i, R_i], never the whole [1, N]. Adee starts at any position and between waves may move step by step (each step costs 1, any number of steps allowed). Output the minimum total number of moves needed to be at a safe position for every wave.

Samples: N = 3, waves [2,2], [3,3], [1,2], [1,1] → 2; N = 10, waves [1,9], [2,10], [1,5], [2,8], [1,2] → 17.

## Answer

[solution.cpp](solution.cpp). Let c_i(x) be the cheapest cost to survive wave i at a safe position x, and g_i its 1-Lipschitz envelope, g_i(x) = min over safe y of c_i(y) + |x − y|. Then c_{i+1} = g_i on the next safe set, and g_i is obtained from g_{i−1} (with g_0 ≡ 0) by keeping it on the safe set and replacing it on the forbidden interval by the tent formed by the two endpoint ramps — the nearest safe positions are optimal because g(y) − y is non-increasing and g(y) + y is non-decreasing for a 1-Lipschitz g. The answer is the minimum of g_{M−1} over the last wave's safe set. Since g is piecewise linear with slopes in {−1, 0, +1}, it is maintained as an interval map (Old Driver Tree); each wave erases the segments inside its interval and inserts at most two new ones, for O(log N) amortised work per wave. Verified on both samples and 300 random small instances against an O(NM) DP using two-sweep distance transforms.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

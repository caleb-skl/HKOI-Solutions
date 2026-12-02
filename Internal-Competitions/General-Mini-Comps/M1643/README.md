# M1643 Split the Sequence

Source: [HKOI Online Judge — M1643](https://judge.hkoi.org/task/M1643) · Standard I/O. (APIO 2014 task.)

## Problem

Given a sequence of n non-negative integers (n ≤ 10^5, a_i ≤ 10^4) and k (1 ≤ k ≤ min(n−1, 200)), split the sequence into k + 1 non-empty contiguous parts in k steps; splitting a part into two new parts X and Y gains sum(X)·sum(Y) points. Maximise the total gain.

## Answer

[solution.cpp](solution.cpp). Over the whole splitting process, each pair of final parts contributes its product exactly once (when their common ancestor part is split), so the total gain is Σ_{i<j} s_i·s_j = (S² − Σ s_i²)/2 for final part sums s_i and total S. Maximising the gain is therefore equivalent to minimising Σ s_i². With prefix sums P, the DP f[t][i] = min_j ( f[t−1][j] + (P_i − P_j)² ) is evaluated with a monotone convex hull trick: lines of slope −2P_j and intercept f[t−1][j] + P_j², queried at increasing x = P_i (P is non-decreasing as a_i ≥ 0), using a deque and __int128 cross-multiplication. O(k·n) overall; the answer is (S² − f[k+1][n]) / 2.

Validated against brute force over all compositions on 150 random small instances (0 mismatches). Sample: `4 1 3 4 0 2 3`, k = 3 → 108.

---
*Statement summarised from the task page. Copyright APIO 2014 organizer. Task used under fair use as a license was not specified.*

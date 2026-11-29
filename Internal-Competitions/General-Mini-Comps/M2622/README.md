
# M2622 Novel Epilogue

Source: [HKOI Online Judge — M2622](https://judge.hkoi.org/task/M2622) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A novel has N chapters in order, chapter i having Pi pages. The chapters must be partitioned, in order and without splitting any chapter, into consecutive volumes. The chapters in each volume must total at most V pages, and each volume's total page count — chapters plus epilogue pages padded at the end of the volume — must be a multiple of 16. A volume whose chapters sum to S therefore needs (16 − S mod 16) mod 16 epilogue pages. Minimise the total number of epilogue pages over all volumes.

## Input

The first line contains N and V. The second line contains N integers P1, …, PN.

## Output

One integer: the minimum total number of epilogue pages.

## Samples

Input:
```
5 32
8 15 6 21 12
```
Output:
```
18
```

Input:
```
4 48
9 6 18 23
```
Output:
```
8
```

## Constraints

1 ≤ N ≤ 2×10^5; 16 ≤ V ≤ 10^9 and V is a multiple of 16; 1 ≤ Pi ≤ V.

Subtasks: (1) 11 pts, N ≤ 500 and Pi > V/2 for all i; (2) 19 pts, N ≤ 5000 and Pi mod 16 = 8 for all i; (3) 16 pts, N ≤ 500; (4) 14 pts, N ≤ 5000; (5) 17 pts, all Pi mod 16 are equal; (6) 23 pts, no additional constraints.

## Answer

[solution.py](solution.py) — DP over chapter prefixes: dp[i] is the minimum epilogue pages for the first i chapters. The cost of a volume depends only on its page sum modulo 16, so for each residue class of the prefix sum, only the in-window j with the smallest dp[j] matters; sixteen monotone queues maintain those minima over the sliding window of volumes whose page sum is at most V, giving an O(N · 16) algorithm. Verified on both samples and against the O(N^2) DP on 300 random instances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

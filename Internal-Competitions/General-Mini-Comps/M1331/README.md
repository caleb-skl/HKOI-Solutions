# M1331 Resources conflict

Source: [HKOI Online Judge — M1331](https://judge.hkoi.org/task/M1331) · Standard I/O · Time limit 2.000 s · Memory limit 128 MB.

## Problem

Alice and Bob must each complete all n tasks independently. Every task takes exactly 1 hour and cannot be paused. Each of them has a fixed order (a permutation of the tasks) in which they must perform them. They cannot perform the same task at the same time, but either may idle. Find the minimum time for both to finish. (1 ≤ n ≤ 1,000,000.)

Sample input 1:

```
5
4 2 3 1 5
1 2 3 5 4
```

Sample output 1: `6` (the page prints an hour-by-hour schedule achieving 6).

Sample input 2:

```
7
1 2 3 4 5 6 7
1 3 2 4 7 6 5
```

Sample output 2: `9`.

## Answer

[solution.cpp](solution.cpp). Model the joint progress as a walk on the grid (i, j) = (tasks done by Alice, by Bob). A diagonal step (i, j) → (i+1, j+1) costs one hour and is legal unless (i+1, j+1) is a blocker point (posA[x], posB[x]) of some task x — exactly the hours when both would do task x. Axis steps cost one hour; if E is the number of axis steps in an optimal walk, the makespan is n + E/2 (E is always even).

The solution runs an exact local-cell DP over the O(n) cells that matter around the blockers: for each blocker (p, q) it keeps the point itself, its doorstep (p−1, q−1), its pass cells (p+1, q) and (p, q+1), and its approach cells (p−1, q) and (p, q−1), plus source (0, 0) and sink (n, n). DP values count axis steps. From any cell, a walk may ride for free along its diagonal line d = i − j to the next cell on that line, or pay 1 for one axis step onto a neighbouring line and then ride to the first cell there. A blocker point can only be entered through its local edges: +2 from its doorstep (two axis steps around it) or +1 from an approach cell. Cells are processed in increasing s = i + j order (counting sort), with per-line cell lists also built by counting sort, so the whole algorithm is O(n log n)-ish with tiny constants — a random permutation with n = 10^6 runs in about 1.1 s of CPU time.

Validation: matched against the full O(n²) grid DP on **every** permutation with n ≤ 7 (5,913 cases) and on 60 random permutations with n = 8..12 (0 mismatches). Several simpler theories (blocker statistics on the difference d = posA − posB, longest-chain statistics, and greedy walking rules) were tested during development and all fail on small counterexamples — the local-cell DP is the simplest model found that agrees with the grid DP everywhere it was checked. Samples: → 6, 9.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

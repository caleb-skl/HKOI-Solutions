# M2414 Block Removal

Source: [HKOI Online Judge — M2414](https://judge.hkoi.org/task/M2414) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N columns with A_i blocks each. An operation selects several non-empty columns and removes one block from each, but any two selected columns must have indices differing by at least K. Queries interleave:

- Type 1 (L, R): the minimum number of operations needed to remove all blocks in columns L … R (hypothetical — the real heights do not change).
- Type 2 (X, V): column X gains V blocks (V negative removes −V blocks; the column is guaranteed to have enough).

## Input

First line: N K Q. Second line: A_1 … A_N. Then Q query lines, each starting with the type T_j.

## Output

One line per type-1 query.

## Samples

Input:
```
5 2 5
1 4 2 2 3
1 1 5
2 2 -1
1 2 3
2 4 3
1 4 4
```
Output:
```
6
5
5
```

## Constraints

1 ≤ N, Q ≤ 2×10^5; 1 ≤ K ≤ N; 0 ≤ A_i ≤ 10^9; −10^9 ≤ V_j ≤ 10^9. Subtasks: (1) 13 pts: no type-2 queries, Q ≤ 5, N ≤ 500, A_i ≤ 500; (2) 18 pts: N, Q ≤ 5000; (3) 22 pts: K = 2; (4) 21 pts: no type-2 queries; (5) 26 pts: no additional constraints.

## Answer

[solution.cpp](solution.cpp) — The answer for [L, R] is the maximum, over all windows of K consecutive columns inside [L, R], of the sum of A over the window (or the sum over [L, R] when the range is shorter than K): any K consecutive columns pairwise conflict, so one operation removes at most one block from such a window (lower bound), and the bound is achievable because the conflict graph of individual blocks is a unit interval graph, hence perfect, so its chromatic number equals its clique number. With S_w = A_w + … + A_{w+K−1}, a point update of A_x adds V to S_w for all w ∈ [x−K+1, x] — a range add — so a lazy segment tree over S (range add, range max) plus a Fenwick tree for short-range sums answers every query in O(log N). Sums are kept in __int128. Verified on the sample, against exact chromatic numbers of the conflict graph on small cases, and against direct recomputation on random update/query sequences.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M2444 Jumping Challenge

Source: [HKOI Online Judge — M2444](https://judge.hkoi.org/task/M2444) · Time limit: 1.500 s · Memory limit: 512 MB · File I/O: read `challenge.in`, write `challenge.out`

## Problem

There are N columns, column i having A_i blocks. For each challenge (L_i, R_i, K_i), Alice jumps from column L_i to column R_i; jumping between adjacent columns costs the absolute difference of their final heights. Before jumping she may place at most K_i blocks in total, only adding blocks (heights never decrease), to minimise the total energy Σ_{j=L_i}^{R_i−1} |h_j − h_{j+1}|. Using fewer than K_i blocks is allowed. Output the minimum energy for each challenge.

Note on the placement range: the statement says blocks may be placed in columns L_i…R_i, but sample challenge 3 shows the destination column's height cannot actually be raised: with A = (3, 2, 1, 5, 4), (L, R, K) = (1, 5, 2), raising column 3 once and column 5 once would give heights (3, 2, 2, 5, 5) with energy 4, yet the printed answer is 5 — matched exactly when column R is kept fixed (placements in L…R−1). The archived solution follows the samples.

## Input

First line: N Q. Second line: A_1…A_N. Then Q lines L_i R_i K_i.

## Output

Q lines with the minimum energies.

## Samples

Input:
```
5 4
3 2 1 5 4
1 4 2
1 4 3
1 5 2
2 4 0
```
Output:
```
4
2
5
5
```
(Challenge 1: raise column 3 once → (3, 2, 2, 5), energy 4. Challenge 2: raise column 2 once and column 3 twice → (3, 3, 3, 5), energy 2. Challenge 4 places nothing: |2−1| + |1−5| = 5. Samples 2–4 are downloadable files.)

## Constraints

1 ≤ N, Q ≤ 2 × 10^5; 1 ≤ A_i ≤ 10^9; 1 ≤ L_i ≤ R_i ≤ N with R_i − L_i ≥ 2; 0 ≤ K_i ≤ 10^15. 20 test cases; Additional Property A: L_i = 1 and R_i = N for all i; B: L_i = 1 for all i.

## Answer

[solution.cpp](solution.cpp) — Raising a maximal constant segment uniformly changes only its two boundary edges; its gain rate is (# higher neighbours) − (# lower neighbours), positive only when all its (existing) neighbours are higher. The greedy water-filling — always raise a maximum-rate segment up to its lower higher neighbour, then merge — is optimal, and produces a gain schedule of (cost, gain) phases with at most one phase per merge. Column R's segment is treated as fixed (see the note above), and a segment that merges into it becomes fixed too. Each distinct (L, R) range is simulated once with unlimited budget; queries sharing the range are answered from the schedule by binary search. Cost per distinct range is O((R − L) log (R − L)); ranges repeated across many queries (in particular the full-range Property A cases) are therefore cheap, while adversarial inputs with 2 × 10^5 distinct long ranges remain expensive. Verified on the sample and against exhaustive search on random small instances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

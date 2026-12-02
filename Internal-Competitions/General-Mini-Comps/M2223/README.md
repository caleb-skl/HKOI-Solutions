# M2223 Drone Racing

Source: [HKOI Online Judge — M2223](https://judge.hkoi.org/task/M2223) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB.

## Problem

A drone races on a 2 × N grid, starting at (2, 1) (bottom-left, marked `s`) and finishing at (2, N) (bottom-right, marked `e`). Cells marked `x` are obstacles that cannot be entered, and cells marked `p` are checkpoints that must all be visited (in any order; cells may be revisited). There are only four moves — there is **no leftward move**:

- forward along the bottom row, (2, x) → (2, x + 1), costing E_a;
- forward along the top row, (1, x) → (1, x + 1), costing E_b;
- ascend, (2, x) → (1, x), costing U;
- descend, (1, x) → (2, x), costing 0.

A move is impossible if it would leave the grid or enter an obstacle. Find the minimum total energy to visit every checkpoint and stop at (2, N), or output −1 if it is impossible.

Input: N; two strings of length N (the top row, then the bottom row) over `s e x p o`; then E_a E_b U (with E_a ≤ E_b guaranteed). Output the minimum energy, or −1.

Constraints: 3 ≤ N ≤ 2 × 10^5; 0 ≤ E_a, E_b, U ≤ 10^9.

## Samples

Sample 1 — input:
```
5
xxoxp
soooe
10 100 1
```
Output:
```
41
```
(Ride the bottom row all the way (4 × 10), ascend once at the last column to collect the checkpoint (1), descend for free.)

Sample 2 — input:
```
23
ooxooooxxppoxooooooooop
soooxxooooooooxooxooooe
3 4 5
```
Output:
```
94
```

Sample 3:
```
13
ooxoxxppoooop
sooxxoxxooooe
20 23 0
```
Output:
```
-1
```

## Answer

[solution.cpp](solution.cpp) — Because the column index never decreases, each column is visited in one contiguous interval, so the checkpoint condition decomposes per column. DP over columns: `dp[r]` is the minimum cost to stand on row r of the current column, having visited every checkpoint up to and including this column and finished this column's vertical moves. Within a column, entering on row e and leaving on row x, the occupied rows must include e, x and every checkpoint row of the column, and only non-obstacle rows. With two rows the cheapest vertical cost is 0 if only the single row e = x is occupied, 0 for a top → bottom exit when both rows are occupied (one free descent), and U in every other both-rows case (exactly one paid ascent: bottom → top, or a there-and-back trip when e = x). The transition to the next column adds the horizontal cost of the row left on (E_b on top, E_a on bottom) and requires the target cell to be enterable. Column 1 starts from the fixed start (bottom row, cost 0 before its vertical moves), and the answer is `dp[bottom]` at column N, or −1 if it stays infinite. O(N) time, O(1) extra memory, int64 throughout.

Testing: all three samples match exactly (sample 3's grid strings were re-read character by character from the judge page on 2026-11-29 to confirm the top row `ooxoxxppoooop`). A Dijkstra brute force over (cell, visited-checkpoint bitmask) states matches the solution on 3,000 randomised small instances (N ≤ 8, at most 8 checkpoints, random obstacles and costs including U = 0 and E_a = E_b), including the −1 cases, and on hand-built edge cases: a checkpoint in column 1 on the top row, a checkpoint on the end column's top row, a bottom-blocked column forcing the top row, a sealed checkpoint, a fully blocked column, and checkpoints on both rows of one column. A random N = 2 × 10^5 instance solves in well under a second.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

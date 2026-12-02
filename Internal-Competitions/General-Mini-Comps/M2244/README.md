# M2244 Dynamic Training

Source: [HKOI Online Judge — M2244](https://judge.hkoi.org/task/M2244) · **Output-only task** (no language restriction, no time/memory limits shown on the page).

## Problem

There are N points in the plane (N even); point i is at (x_i, y_i). Pair up the points — partition them into N/2 pairs — so that the total cost, the sum of the Euclidean distances of the pairs, is minimised. The output for a case is a single line with the N indices a_1, b_1, a_2, b_2, …, a_{N/2}, b_{N/2} (each of 1..N used exactly once), where (a_j, b_j) is the j-th pair.

This is an **output-only** task: there is no program to submit to the judge. The judge distributes the inputs as files (input.zip, about 2^24 bytes) and you upload one output file per case:

| Case | Input file | N | Max coordinate |
|---|---|---:|---:|
| 1 | 1.txt | 6 | 100 |
| 2 | 2.txt | 1000 | 10^9 |
| 3 | 3.txt | 100000 | 10^9 |

Each input file starts with N followed by N lines of x_i y_i. Scoring is relative to the organisers' best: if T is your total cost and D is the best total cost found by the organisers, a case scores 10 × 10^{(T/D)^{0.85}} %. The judge's input files are not available here, so this entry archives a solver program that produces a pairing for any input in the judge's format; running it on a case file gives a ready-to-upload output line.

## Sample

Input (points (0, 0), (0, 1), (1, 3), (2, 2), (3, 0), (3, 3), as rendered on the page):
```
6
0 0
0 1
1 3
2 2
3 0
3 3
```
Output:
```
1 2 3 6 4 5
```
The statement gives this pairing as optimal; its cost is 1 + 2 + √5 ≈ 5.236.

## Answer

[solution.cpp](solution.cpp) — a standalone program reading the judge input format from stdin and printing the pairing on one line. Exact minimum-weight perfect matching is infeasible at N = 100000, so the program is a deterministic heuristic, with an exact path for small N:

- **N ≤ 22 — exact.** DP over subsets (2^N states): dp[mask] is the cheapest pairing of exactly the points in mask. This covers case 1 (N = 6) with a provably optimal answer.
- **Larger N — heuristic.**
  1. *Construction:* recursive median split — split the point set along its wider-spread coordinate at the median (keeping block sizes even) down to blocks of ≤ 32 points, paired greedily by nearest neighbour inside each block.
  2. *Descent:* alternate two local moves until neither improves — 2-swaps (re-pair two pairs both ways, tried whenever one pair's point is among the 16 nearest neighbours of the other's, via a uniform grid index) and 3-pair rewirings (replace three nearby pairs by the cheapest of the 15 matchings of their six points).
  3. *Iterated local search:* repeat random kicks — shuffle the points of a few pairs and re-pair them — followed by re-descent, keeping the best pairing seen (fixed-seed splitmix64 RNG, so runs are reproducible). Pure descent can stall well above the optimum (we measured a 2-swap/3-pair local optimum 18% above optimal on a random N = 24 instance); the kicks cross those multi-pair barriers.

Testing: the sample reproduces the statement's pairing and cost exactly. Against brute-force optima the program is exact on 720 randomised small instances (N ≤ 16, including duplicate-heavy ones) and on 80 randomised medium instances (N = 24–26, checked against an independent subset-DP solver), with worst gap 0.000%. On larger random instances it always produces a valid perfect pairing and beats a plain nearest-neighbour greedy by a wide margin (total cost ≈ 0.74× of greedy at N = 1000). At N = 100000 with coordinates in [0, 10^9) it runs in ≈ 5.6 s on this (throttled) VM; adversarial shapes — all points identical, points on a line (where it finds the provable optimum 50000), a dense 100×100 range — all finish in under 2 s. Repeated runs give byte-identical output.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M1961 Lighthouse

Source: [HKOI Online Judge — M1961](https://judge.hkoi.org/task/M1961) · Function task, 1.000 s, 256 MB; C/C++/Pascal only. Implement `investigation(int N)` using `bool detectLight(int x, int y)` and `void report(int x, int y)`.

## Problem

A lighthouse stands at an unknown integer point (x, y) with −N ≤ x, y ≤ N (N ≤ 10^4). The investigation starts at an unknown time s ∈ {0, …, 7} seconds after midnight; every `detectLight`/`report` call advances the time by one second. At time t, with r = t mod 8, the beam illuminates the 5 points (x + a_i, y + b_i) given by row r of the statement's table (rows 2, 4, 6 repeat one point, so only 4 distinct points):

| r | offsets (a, b) |
|---|---|
| 0 | (0,0) (−1,0) (0,1) (−1,1) (−2,1) |
| 1 | (1,0) (0,0) (1,1) (0,1) (0,2) |
| 2 | (1,1) (1,0) (2,1) (1,2) |
| 3 | (0,1) (1,1) (0,2) (1,2) (0,3) |
| 4 | (0,1) (0,0) (−1,1) (−1,2) |
| 5 | (−1,1) (0,1) (−1,2) (0,2) (−1,3) |
| 6 | (−1,0) (−1,1) (−2,0) (−1,2) |
| 7 | (0,0) (−1,0) (0,1) (−1,1) (0,2) |

`report` must be called within 500 calls in total. The score for a correct case is 100(1 − C/Cmax), with Cmax = 10, 12, 14, 16, 18 for N ≤ 10, 100, 1000, 10^4, 10^4 (subtasks 1–5).

Two quirks worth recording. First, the statement's own sample run contradicts its table at the third call (it claims `detect(0, 3)` is true at t = 2 for a lighthouse at (0, 1), but offset (0, 2) is not in row 2); the table and the two worked examples at 00:00:00/00:00:01 agree with each other, so the table is what is implemented here. Second, the downloadable **sample grader does not implement this statement**: probing it shows its `detectLight` returns true for a whole 45° wedge of points rotating each second (not 5 points), and it scores C = 8 as 100 where the statement's formula gives 20 for subtask 1. It does, however, reject queries outside [−N, N]² as "invalid coordinates", so this solution never queries outside the square (the statement does not forbid it, but nothing is lost: pattern points outside the square are uninformative to query directly).

## Answer

[solution.cpp](solution.cpp) — A candidate is a (position, s) pair. For **N ≤ 10** all 441·8 candidates are maintained explicitly; each call queries the in-square point minimising the expected remaining candidates (sum of squares of the two outcome counts), which favours maximal elimination while the set is large and balanced splits once it is small, and reports as soon as all survivors agree on the position. Verified exhaustively against a statement-exact simulator: all 3,528 (position, start-offset) cases at N = 10 are found correctly, worst case C = 205, mean ≈ 67 — always inside the 500-call cap.

For **N > 10**, full coverage within 500 calls is impossible for *any* strategy (a false answer eliminates at most 40 of the (2N+1)²·8 candidates — indeed even C < Cmax is information-theoretically unattainable in the worst case for every subtask, since 2^(Cmax−1) is smaller than the number of positions). The solution therefore probes a 3×3 lattice centre-out in 8-call blocks: the union of the 8 patterns meets every residue class mod (3, 3), so every position is detectable from some lattice point given a full 8-phase block, and a hit leaves only a handful of candidates for the greedy finisher. In simulation this finds central positions quickly even at N = 1000 (e.g. C = 15–97 within |x|, |y| ≤ 10); positions far from the centre may exhaust the budget, in which case the centre is reported as a best effort.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

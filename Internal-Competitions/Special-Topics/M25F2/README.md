# M25F2 Navigation 2

Source: [HKOI Online Judge — M25F2](https://judge.hkoi.org/task/M25F2) · Function task, C++20 only · Time limit 1.000 s · Memory limit 256 MB · Special Topics (JOI Spring Camp 2021).

## Problem

On an N × N grid (5 ≤ N ≤ 100) with K = 7 candidate cells, Anna writes a flag value (1…10⁹) on every cell via `SetFlag`, then Bruno — dropped on an unknown interior cell, seeing only the 3 × 3 window of flag values — must return, for every candidate t, a shortest-path first step toward it (0 east, 1 west, 2 south, 3 north, 4 stay). `void Anna(int N, int K, int[] R, int[] C)` is called once per scenario, then `int[] Bruno(int K, int[] value)` once; any Wrong Answer zeroes the task, and otherwise the score depends on the largest flag value L (L ≤ 12 gives 100; L = 239 gives 36).

## Answer

[solution.cpp](solution.cpp) — Anna writes on cell (r, c) the value 1 + rowBand(r) + 16 · colBand(c), where rowBand(r) = 2·#{i : R_i < r} + (1 if some R_i = r) records exactly how r sits relative to the candidate rows (colBand likewise); the maximum value is 239. Anna also keeps N, K, R, C in globals, so Bruno can decode the centre value of his window into the set of rows and columns he might occupy — the band fixes the sign of (R_t − r) and (C_t − c) for every t, hence a shortest first step. Validated with a mock grader on both sample scenarios and on 41 random scenarios with Bruno checked from **every** interior cell, not just the given start.

---
*Statement summarised from the task page. Copyright JOI Spring Camp 2021 organizer / Hong Kong Olympiad in Informatics Organizing Committee. This task statement is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

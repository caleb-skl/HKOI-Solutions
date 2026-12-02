# M1503 Valentine Going Home

Source: [HKOI Online Judge — M1503](https://judge.hkoi.org/task/M1503) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

N stops at given coordinates (stop 1 at the origin), M undirected routes with Euclidean lengths. A move A → B is legal only if B's distance from the origin is strictly greater than A's. Maximise the total distance travelled from stop 1 to stop N (tolerance 10⁻⁶), or output −1 if unreachable. N, M ≤ 1000; coordinates up to ±(2³¹−1).

Samples: 1 → 2 → 4 giving 2√10 ≈ 6.324555; a blocked chain → −1.

## Answer

[solution.cpp](solution.cpp). Legal moves strictly increase the origin distance, so stops sorted by squared origin distance form a DAG; the answer is its longest path from stop 1. Squared distances reach ~2·(2³¹)² — compared in __int128 — and lengths are accumulated in long double. (N = 1, start = destination, is undefined by the statement; the solution outputs 0.) Verified against exhaustive path search on random graphs.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

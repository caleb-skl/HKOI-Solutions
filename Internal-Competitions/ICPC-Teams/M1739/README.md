# M1739 How to Run Fast

Source: [HKOI Online Judge — M1739](https://judge.hkoi.org/task/M1739) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given an undirected graph with N ≤ 10⁵ cities and M ≤ 10⁵ roads with walking times t_i, output for each city 2..N the number of fastest routes from city 1, modulo 1,000,000,007 (0 when unreachable).

The statement also describes highways and lanes with a running mechanic, but the input gives no per-road type and nothing encodes it; all five samples — including the counts, the parallel-edge cases, and the printed explanation for Sample 1, which speaks only of walking — match plain shortest-path counting with edge weight t_i, so that is what is implemented (the dangling paragraph is documented here rather than invented into rules).

## Answer

[solution.cpp](solution.cpp). Dijkstra from city 1 with shortest-path counting; parallel edges accumulate counts separately, unreachable cities output 0. Verified on all five samples and 80 random small graphs against a reference implementation.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

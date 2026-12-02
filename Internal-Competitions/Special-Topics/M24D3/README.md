# M24D3 SPFA Battle / Hacking Phase

Source: Internal Competitions / Special Topics — M24D3 SPFA Battle / Hacking Phase. Function task, C++20 only, 1.500 s / 1024 MB.

## Problem

Identical in substance to M24D1 (the "(Testing)" twin): implement `generate_hack_case()` in the provided `Submission` class, returning N and calling `Grader::report_edge(u, v, w)` exactly M times for a directed weighted graph with `1 ≤ N, M ≤ 5 × 10^5` and `0 ≤ w ≤ 10^12`, so that competitor SPFA implementations (run from vertex 1, 0.5 s each) time out. Differences from M24D1's page: the title has no "(Testing)" suffix, the memory limit is 1024 MB instead of 64 MB, and the page adds a **source-size limit of 4 KB** (compilation error otherwise) in place of M24D1's static-memory note (the judging paragraph still mentions the 4 MB static-memory rule). The sample grader output is the same 4-vertex, 5-edge example as M24D1.

## Answer

The same construction as M24D1, filed identically: a narrow grid of R = 83333 rows × 3 columns with right edges of weight 0, down edges of weight 1, and a weight-0 wrap edge from each row's end to the next row's start — N = 249,999, M = 499,994, and a measured **10,416,708,333 queue pops** for a FIFO SPFA (≈ 100 s against the 0.5 s limit). The source is about 1.3 KB, inside this task's 4 KB limit, uses no static memory, and generates the graph in a single deterministic loop. See M24D1's README for the tuning experiments behind the shape (rows drive the pop count; C = 2 collapses; diagonals hurt).

Validated with M24D1's official sample grader (the two tasks share the `spfahack.zip` template): graph accepted, standard SPFA cut off at the 0.5 s limit.

File: `solution.cpp` (C++20, in the judge's template format).

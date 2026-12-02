# M24D1 SPFA Battle / Hacking Phase (Testing)

Source: Internal Competitions / Special Topics — M24D1 SPFA Battle / Hacking Phase (Testing). Function task, C++20 only, 1.500 s / 64 MB.

## Problem

Submit a single test case that makes SPFA run as slowly as possible. Implement `generate_hack_case()` in the provided `Submission` class; it returns N and calls `Grader::report_edge(u, v, w)` exactly M times for a directed weighted graph with `1 ≤ N, M ≤ 5 × 10^5` and `0 ≤ w ≤ 10^12` (self-loops and repeated edges allowed). SPFA is run from vertex 1. The program must be deterministic and finish generating within 0.5 s with under 4 MB of static memory. On the judge, the score is determined by how many competitor SPFA implementations time out (0.5 s each) on the supplied graph; the results page has a correctness subtask (must be fully Accepted) followed by the benchmark subtask, where TLE verdicts are the goal.

Sample grader output for the template's example graph: `OK: 0.001s` followed by the 4-vertex, 5-edge graph.

## Answer

A narrow grid, R rows × 3 columns (vertex `i·3 + j + 1`), with three edge families, all emitted row by row:

- right: (i, j) → (i, j+1), weight 0;
- down: (i, j) → (i+1, j), weight 1;
- wrap: (i, 2) → (i+1, 0), weight 0.

With R = 83333: N = 249,999, M = 499,994. Distances increase by 1 per row, but the queue processes the grid in an order that lets each row's improving wave re-relax everything below it: a FIFO SPFA pops each vertex about R/2 times. Measured locally by counting pops on the generated graph: **10,416,708,333 pops** (≈ 100 s at the sample grader's ~10⁸ pops/s, against the 0.5 s limit). Wider grids are far weaker (pops ≈ N·R/2, so rows are what matters), C = 2 collapses to a simple path (one pop per vertex), and diagonal edges also hurt — all verified experimentally before choosing C = 3.

Validated with the official sample grader and template downloaded from the task page: the grader accepts the graph (no Error) and its standard SPFA hits the 0.5 s cutoff (`OK: 0.535s`, the run being mostly the unfinished SPFA). Generation is a single loop with no static data.

File: `solution.cpp` (C++20, in the judge's template format).

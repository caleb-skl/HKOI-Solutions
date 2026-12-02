# M26A2 Square or Rectangle?

Source: [HKOI Online Judge — M26A2](https://judge.hkoi.org/task/M26A2) · Function task (C++20) · Time limit 1.000 s · Memory limit 256 MB · Special Topics (statement credited to the IOI 2020 organiser, CC BY 4.0).

## Problem

Implement `bool am_i_square(int N)`, using queries `bool inside_shape(int X, int Y)` (1-indexed, row first), to decide whether a hidden axis-aligned shape on an N × N grid is a square or a non-square rectangle. In tests N = 100 and the shape covers at least 4% of the grid; subtask 1 guarantees at least 25% with a query limit of 40, subtask 2 allows 10000 queries with partial scoring that rewards using few.

## Answer

[solution.cpp](solution.cpp). Probe a lattice with spacing 25 (any shape covering ≥ 25% has a side of at least 25 cells, so a lattice point lands inside); if that fails, probe a spacing-4 lattice (any side of a ≥ 4% shape is at least 4 cells). From the inside cell found, binary-search the four boundaries along its row and column and compare height with width. Worst case is about 650 queries — comfortably inside subtask 2's limit, though not tuned for subtask 1's 40. Verified with a mock grader built to the sample-grader protocol (the sample test, plus 300 random shapes with area ≥ 4%; maximum 596 queries observed).

---
*Statement summarised from the task page. Copyright IOI 2020 organiser / Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution 4.0 International licence.*

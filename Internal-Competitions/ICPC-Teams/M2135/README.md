# M2135 Fall Guys

Source: [HKOI Online Judge — M2135](https://judge.hkoi.org/task/M2135) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

An M × M board (2 ≤ M ≤ 30) runs N rounds (1 ≤ N ≤ 100). In round i every cell shows one of four fruits (each fruit appears at least once), and a target fruit F_i is announced; you must end the round standing on a cell showing F_i. Moving between rounds costs Manhattan distance. Given the start cell and all boards and targets in advance, output the minimum total steps and one optimal sequence of end-of-round cells.

Sample: N = 2, M = 3, start (3, 3), targets O then B → total 4, cells (2, 1), (3, 1).

## Answer

[solution.cpp](solution.cpp). DP over rounds: dp_i(cell) = minimum total steps ending round i on that cell, transitioning from every cell of the previous round's target-fruit set (at most 900 × 900 per round), with parent pointers reconstructing one optimal route. Verified on the sample and 150 random small boards against brute-force enumeration of all routes, including a check that the printed route is valid and attains the printed total. (The statement calls the minimum both S and t in different places; that is only a naming inconsistency.)

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

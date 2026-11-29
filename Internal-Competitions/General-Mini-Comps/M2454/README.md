# M2454 The Great Awakening

Source: [HKOI Online Judge — M2454](https://judge.hkoi.org/task/M2454) · Output-only task (10 test cases, input files awake1.in … awake10.in downloadable from the task page, with a visualiser vis.py)

## Problem

N robots stand at distinct integer points (x_i, y_i), 1 ≤ x_i, y_i ≤ 15000, sorted by x then y. All are asleep; one chosen robot starts awake. An awake robot moves freely in the plane (Euclidean distance = time); when it reaches a sleeping robot's position, that robot wakes and can move too. Each robot has an ordered list of wake-up targets: after being woken it visits its targets one by one in the given order, moving in straight lines. Every robot must appear exactly once, either as the initially awake robot r′ or as someone's target. Minimise the makespan T, the latest wake-up time.

Output (one file awakeX.out per case): the first line is r′; then N lines, the i-th being len_i followed by robot i's targets in order.

Scoring per case (10 points each): invalid plan or not all robots woken → 0. Otherwise, with T_0 and T_10 from the table below: T ≤ T_10 → 100%; T > T_0 → 0%; in between, with F = T_10 / T, the score is (10 + 4.5 × 20^(F^0.95))%. The cases: (N, T_0, T_10) = (15, 100, 17.02), (27, 300, 49.05), (139, 2700, 394.88), (300, 1500, 95.31), (1000, 35000, 2836.1), (5000, 8000, 364.14), (11000, 200000, 7333.2), (22000, 130000, 4936.83), (60000, 50000, 2285.54), (100000, 300000, 10784.28). All output files go in the root of a zip of at most 2^24 bytes.

## Sample

Input (awake0.in):
```
5
1 1
1 2
1 3
1 4
5 2
```
Output:
```
4
0
1 5
1 2
2 3 1
0
```
(Robot 4 wakes 3 at time 1 and 1 at time 3; robot 3 wakes 2 at time 2; robot 2 wakes 5 at time 6 — makespan 6.)

## Answer

[solution.cpp](solution.cpp) — A solver program (read one input file on stdin, write the plan on stdout). Heuristic: an event-driven greedy broadcast — a robot that finishes a trip is immediately sent to the nearest still-asleep robot (nearest-neighbour search over a uniform grid, targets reserved when assigned), and the starting robot is the best of a few candidates (all robots when N ≤ 60). It reproduces the sample's optimal makespan of 6 exactly, and its plans were validated (every robot woken exactly once; simulated makespan equals the reported one) on random instances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M2524 Byteland Truck Simulator

Source: [HKOI Online Judge — M2524](https://judge.hkoi.org/task/M2524) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Byteland has N cities joined by H highways and F ferry routes, all bidirectional, with travel times in whole hours; the network is connected. Bob delivers goods from city 1 to city N. His fatigue starts at 0 and must never exceed K. Driving a highway for one hour raises fatigue by 1; a ferry hour lowers it by 1, never below 0. At any city's motel Bob may rest exactly K hours to reset fatigue to 0, as often as he likes. Find the minimum total time, including rests.

(The page also served a different statement on its first loads — choosing highways to build and trucks to route for maximum profit — whose first sample is inconsistent with its own input (at most 5 units can be delivered, not the 10 claimed); it is not archived beyond this note.)

## Input

First line: N H F K. Next H lines: u_i v_i h_i (highway taking h_i hours). Next F lines: s_i t_i f_i (ferry route taking f_i hours).

## Output

One integer: the minimum number of hours.

## Samples

Input:
```
3 2 0 10
1 2 5
2 3 10
```
Output:
```
25
```
(Drive 1→2 (5 h, fatigue 5), rest 10 h at city 2, drive 2→3 (10 h, fatigue 10): 5 + 10 + 10 = 25.)

Input:
```
4 2 1 10
1 2 10
3 4 10
2 3 20
```
Output:
```
40
```
(Highway 1→2 (fatigue 10), ferry 2→3 (20 h, fatigue falls to 0), highway 3→4 (fatigue 10); no rest needed.)

## Constraints

2 ≤ N ≤ 10^4; 0 ≤ H, F ≤ 10^4; 1 ≤ h_i ≤ K ≤ 10; 1 ≤ f_i ≤ 100. No two highways (and no two ferries) join the same pair of cities. Subtasks: (1) 13 pts, H = 0; (2) 24 pts, K = 1 and all times 1; (3) 18 pts, F = 0; (4) 45 pts, no additional constraints.

## Answer

[solution.py](solution.py) — Dijkstra over states (city, fatigue) with fatigue in 0…K (K ≤ 10, so at most 11×10^4 states): a highway edge raises fatigue by its hours (forbidden above K), a ferry edge lowers it (floored at 0), and resting is an edge from (city, f > 0) to (city, 0) costing K. The answer is the best distance over all fatigue levels at city N. Verified on both samples.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*

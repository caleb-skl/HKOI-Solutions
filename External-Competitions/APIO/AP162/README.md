# AP162 Fireworks

Source: [HKOI Online Judge — AP162](https://judge.hkoi.org/task/AP162) · APIO 2016 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A single switch sits at junction 1. Junctions 1 to N and explosives N+1 to N+M are connected by fuses forming a tree. A spark leaves the switch at time 0 and travels along the fuses at constant speed, spreading at each junction, so an explosive goes off at a time equal to the total fuse length on the path from the switch. The length of any fuse may be changed (lengths must stay non-negative); changing a fuse costs the absolute difference in length. Adjust the lengths so that all explosives go off at the same time, minimising the total cost.

## Input

The first line contains N and M. Then follow N+M−1 lines, for i = 2 to N+M: P_i and C_i, where P_i (1 ≤ P_i < i) is the junction that node i is connected to and C_i (1 ≤ C_i ≤ 10^9) is the length of that fuse. Every junction other than the switch is connected to more than one fuse, so every leaf of the tree is an explosive.

## Output

One integer: the minimum total cost.

## Samples

Input:
```
4 6
1 5
2 5
2 8
3 3
3 2
3 3
2 9
4 4
4 3
```
Output:
```
5
```

(The original explosion times are 13, 12, 13, 14, 17, 16. Equalising at time 14 — lengthen the fuses 2→3 by 1 and 3→E2 by 1, shorten 2→4 by 2 and 4→E5 by 1 — costs 5; equalising at time 13 costs 6.)

## Subtasks

1. (7 points) N = 1, M ≤ 100.
2. (19 points) N + M ≤ 300 and the longest switch-to-explosive distance is at most 300.
3. (29 points) N + M ≤ 5000.
4. (45 points) N + M ≤ 300000.

## Answer

[solution.py](solution.py) — exact dynamic programming over distance: for each node u, g_u[s] is the minimum cost inside u's subtree that puts every explosive below u at distance exactly s from u. An explosive has g[0] = 0 and g[s>0] = infinity; a junction folds in each child v (fuse length c) by the convolution min over new lengths c' of |c' − c| + g_v[s − c']. The answer is min over s of g_1[s]. The table runs up to the total fuse length, so this is an exact reference implementation practical for moderate totals; the intended full-scale method is the slope trick applied to the same convex functions g_u. Verified on the sample and against complete enumeration of all length assignments on 40 random tiny trees.

---
*Statement summarised from the task page. Copyright APIO 2016 organizer. Task used under fair use as a license was not specified.*

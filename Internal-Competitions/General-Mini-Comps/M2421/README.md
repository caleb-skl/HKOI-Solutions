# M2421 Hat Traveller

Source: [HKOI Online Judge — M2421](https://judge.hkoi.org/task/M2421) · Time limit: 1.500 s · Memory limit: 256 MB · C++20 only

## Problem

There are N towns and M bidirectional roads in a connected graph. K hat groups each have their own hat. Road i connects U_i and V_i and is controlled by group X_i (X_i = 0 means uncontrolled). Travelling along a road takes 1 unit of time. You must wear a hat at all times: on a road controlled by a group you must wear that group's hat; on an uncontrolled road any hat may be worn. You carry every group's hat, and changing hats takes 1 unit of time. For each of Q plans (S_j, T_j), find the minimum total time (roads + hat changes) to travel from S_j to T_j; the first hat is free, and you may end wearing any hat.

## Input

First line: N M K. Then M lines U_i V_i X_i. Then Q, then Q lines S_j T_j.

## Output

Q lines, the shortest time for each plan.

## Samples

Input:
```
6 6 2
1 2 1
1 2 2
2 3 2
2 4 1
4 5 1
5 6 0
3
1 3
1 6
3 5
```
Output:
```
2
5
4
```
(Plan 2's explanation on the page travels 1 → 2 → 4 → 5 wearing hat 1, changes to hat 2 at town 5, then rides 5 → 6. Note: as transcribed here the last road is `5 6 0`, but the page's explanation and figure both have the traveller change to hat 2 at town 5 specifically to ride that road, which is only necessary if it is controlled by group 2 — with an uncontrolled last road the same route needs no change and the answer would be 4, not 5. The archived program follows the stated rules; it reproduces all three outputs with the last road read as group 2, and samples 2 and 3 below exactly as printed.)

Input:
```
6 6 2
1 2 1
1 2 2
2 3 2
2 4 0
4 5 1
5 6 0
3
1 3
1 6
3 5
```
Output:
```
2
4
4
```

Input:
```
5 4 2
1 2 1
2 3 0
3 4 0
4 5 1
3
1 3
1 5
3 5
```
Output:
```
2
4
2
```

## Constraints

2 ≤ N ≤ 1000; 1 ≤ K ≤ M ≤ 2000; 1 ≤ Q ≤ 3×10^5; 0 ≤ X_i ≤ K. Subtasks: (1) 7 pts: the graph is a path, Q ≤ 5; (2) 16 pts: every road controlled, N, M ≤ 700, Q ≤ 5; (3) 18 pts: every road controlled, N, M ≤ 700; (4) 19 pts: N, M ≤ 300; (5) 23 pts: each group controls at most 5 roads, N, M ≤ 700; (6) 17 pts: no additional constraints.

## Answer

[solution.cpp](solution.cpp) — Dijkstra over the (town, hat) state graph, where riding a road of colour h or 0 keeps the hat, and hat changes are routed through a per-town auxiliary state (town,h) → aux costs 1, aux → (town,h) costs 0, so a change costs exactly 1. An optimal route never repeats a town (a cycle costs at least 2 road units and saves at most a 1-unit change), so distances are at most 2N−2 and Dial's bucket Dijkstra applies; one run per distinct query source, stopping once all of that source's targets are settled. Verified on the samples and against an explicit state-graph Dijkstra on random small graphs. Note: the judge page also intermittently served a different, dynamic variant of this task (weighted roads and two query types) on the first loads; it could not be recaptured in full, so only the stable variant above is archived.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

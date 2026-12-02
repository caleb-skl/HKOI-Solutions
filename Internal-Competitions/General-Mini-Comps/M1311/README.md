# M1311 Dokodemo Door

Source: [HKOI Online Judge — M1311](https://judge.hkoi.org/task/M1311) · Standard I/O.

## Problem

Nobita must travel from location 1 to location N in an unweighted undirected graph (each road takes 1 hour to walk). On any road he may instead teleport across it in 0 hours, but each road can be teleported on at most once. Minimise the number of teleports while keeping the total travel time within C hours; output −1 if N is unreachable. (N, M, C ≤ 10^5. The statement says "in C hours" without "at most"; this solution uses the standard "within C hours" reading.)

## Answer

[solution.cpp](solution.cpp). On any route with L roads and total walking time at most C, at least L − C roads must be teleported, and teleporting exactly L − C of them (walking the other C) achieves it — so the answer is max(0, D − C), where D is the fewest roads on any 1-to-N route, i.e. a plain BFS distance. Validated against an independent state-space search over (node, set of teleported roads, time) on 200 tiny graphs (0 mismatches). Sample: → 1.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

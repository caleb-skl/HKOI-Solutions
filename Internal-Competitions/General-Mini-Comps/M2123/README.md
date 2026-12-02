# M2123 Pui Pui

Source: [HKOI Online Judge — M2123](https://judge.hkoi.org/task/M2123) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB.

## Problem

Pui Pui travels from station 1 to station N without going back. Pui Pui has a hunger level, which starts at M at station 1. Travelling from station i to station i+1 takes H seconds, where H is the hunger level at station i (after any eating there); on arrival at station i+1 the hunger level rises by 1, but cannot exceed M. At station i (i < N), Pui Pui may spend T seconds to take a rest and eat any number of the C_i carrots available at that station; each carrot lowers the hunger level by 1 (never below 0), and eating itself takes 0 seconds. Find the minimum total time needed to arrive at station N.

Input: N M T on the first line; then C_1, …, C_{N−1} (C_N is not given, as no eating is needed at station N). Output a single integer, the minimum total time.

Constraints: 2 ≤ N ≤ 3000; 2 ≤ M ≤ 3000; 0 ≤ C_i, T ≤ 10^9.

## Sample

Input:
```
6 6 3
3 0 10 0 0
```
Output:
```
16
```
(Eat 3 carrots at station 1 (hunger 6 → 3) and 5 at station 3 (hunger 5 → 0); the five legs cost 3, 4, 0, 1, 2 = 10 seconds, plus two rests of 3 seconds each: 10 + 6 = 16.)

## Note on versions

The judge page rotates between two different problems under this task ID. This solution implements the **hunger level** version above, which was the live version when the statement was researched (2026-11-29, confirmed again on first load in a fresh session). A **fixed travel times** version was also observed (travel times T_i given as input, "eat exactly M carrots", each carrot taking 1 second), but its own sample explanation uses the hunger mechanics verbatim — it appears to be a corrupted merge of the two drafts — so it is deliberately not implemented here.

## Answer

[solution.cpp](solution.cpp) — DP over stations: f[h] = minimum time to be at the current station with hunger h, before eating there; f[M] = 0 at station 1. From hunger h at station i there are two moves to station i+1: do not rest, arriving with hunger min(h + 1, M) at added cost h; or rest and eat e carrots (1 ≤ e ≤ min(C_i, h)), arriving with hunger min(h − e + 1, M) at added cost T + (h − e). Eating the maximum e = min(C_i, h) always dominates eating less: the immediate cost T + (h − e) decreases as e grows, and a lower hunger is never worse for the future because the dynamics are monotone in hunger (from a lower hunger, mimicking any strategy available from a higher one keeps every later hunger level, and hence every later leg cost, no larger). With eat-max, each state has O(1) transitions, giving O(N · M) time and O(M) memory, in int64.

Testing: the sample matches exactly (16, via the sample's own eating pattern — eat-max eats 3 at station 1 and 5 at station 3). The solution was compared on 1500 random small cases (N ≤ 10, M ≤ 10, C_i ≤ 6, T ≤ 5) and 300 random medium cases (up to N = 30, M = 40, with T and C_i up to 10^9) against two independent references — a DP that tries every eat count e, and a Dijkstra shortest-path search over (station, hunger, carrots eaten at this station) with per-carrot edges — with exact agreement everywhere; this also settles the eat-max claim empirically. Edge cases include T = 0, C_i = 0 everywhere, N = 2, and huge carrot supplies. A random N = M = 3000 instance solves in about 0.02 s.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

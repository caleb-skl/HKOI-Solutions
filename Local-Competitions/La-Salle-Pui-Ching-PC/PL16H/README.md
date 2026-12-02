# PL16H — Pokemon GO

Source: La Salle–Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL16H). Time limit 2.000 s, memory 256 MB. (The problem statement is © La Salle-Pui Ching Programming Challenge.) The group list title "A Magic Problem" is stale; the page title is "Pokemon GO" and governs.

## Problem

A connected undirected graph has N ≤ 1000 Pokestops and M ≤ 5000 routes with lengths up to 10^9. Find a walk (vertices and routes may repeat) from A to B of total length exactly K ∈ {2000, 5000, 10000}, output as the sequence of visited Pokestops, or output Impossible.

## Answer

`solution.cpp` (C++20). All lengths are positive, so a walk of total length K uses only routes of length ≤ K. Reachability over (vertex, exact length) states — a DAG in the length coordinate — with parent pointers gives a walk whenever (B, K) is reachable, in O(K·(N + M)) time.

## Verification

Sample 1 reproduces the printed walk 1 2 3 2 3 4 (total 2000); Sample 2 gives Impossible (all lengths multiples of 30, K = 5000). On 200 random connected graphs, existence matched an independent set-based reachability computation, and every output walk was re-checked edge by edge (valid routes, endpoints A and B, exact total K).

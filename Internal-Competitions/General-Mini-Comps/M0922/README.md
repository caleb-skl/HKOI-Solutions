# M0922 Simple 123

Source: [HKOI Online Judge — M0922](https://judge.hkoi.org/task/M0922) · Standard I/O · Time limit 1.000 s · Memory limit 32 MB.

## Problem

There are N cities. For any two cities X and P, let z = (aX + P) mod b with given constants a, b. If z ≥ 3 there is no direct road from X to P; if z < 3 there is a road of length z + 1. Print the minimum distance from S to E, or −1 if E is unreachable. Input: N; then a b; then S E. (1 ≤ N ≤ 5,000,000; the total number of roads is < 50,000,100; 0 ≤ a ≤ 400; 1 ≤ b ≤ 10^9.)

Sample: N = 4, a = 1, b = 4, S = 1, E = 2 → `3` (1→3 has z = 0, length 1; 3→2 has z = 1, length 2; the direct 1→2 has z = 3, no road).

## Answer

[solution.cpp](solution.cpp). The rule is asymmetric in X and P, so the roads are treated as directed from X to P, as the statement's "road from X to P" says. Edge weights are only 1, 2 or 3, so Dijkstra runs in Dial bucket form: pending distances span at most the maximum edge weight, so four circular buckets indexed by distance mod 4 suffice, with the distance array (20 MB at N = 5·10^6) as the main memory. Out-edges are generated on the fly — from X the targets are exactly the P ∈ [1, N] with P ≡ r − aX (mod b) for r = 0, 1, 2 — and the search stops when E is extracted. Verified against an explicit-graph Dijkstra on 200 random small instances (0 mismatches), and a full-size case (N = 5,000,000, ~3·10^7 roads) runs in about half a second; the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

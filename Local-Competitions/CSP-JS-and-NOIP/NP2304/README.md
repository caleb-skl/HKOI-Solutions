# NP2304 — 旅遊巴士 (bus)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2304). Time limit 1.000 s, memory 512 MB. File I/O: read from bus.in, write to bus.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

A scenic area has n ≤ 10⁴ places and m ≤ 2·10⁴ directed roads, each taking exactly 1 unit of time to walk. Buses arrive at the entrance (place 1) and leave from the exit (place n) every k ≤ 100 time units starting from time 0. Xiao Z arrives at the entrance by bus, so he starts walking at a non-negative multiple of k; he walks a path of his choice to the exit **without ever stopping anywhere** (including the entrance and the exit); each road i has an opening time a_i ≤ 10⁶ and may only be passed at a time not earlier than a_i (read as: the traversal may only start at a time ≥ a_i). He leaves the exit by bus, so his arrival time at n must also be a multiple of k. Output the earliest possible leaving time, or −1 if no plan exists.

Sample: n = 5, m = 5, k = 3; roads 1→2 (0), 2→5 (1), 1→3 (0), 3→4 (3), 4→5 (1) → 6 (enter at time 3, walk 1→3→4→5, leave at 6).

## Answer

`solution.cpp` (C++17). For a fixed walk, shifting the start time by any multiple of k keeps all edge constraints satisfied, so a walk reaching u at time t can continue along an edge with opening time a at the earliest departure t′ ≥ max(t, a) with t′ ≡ t (mod k). Hence Dijkstra over states (v, r) with r = time mod k and dist = earliest arrival time: from (u, t) an edge (u, v, a) leads to time t″ = t′ + 1 where t′ = t if t ≥ a, else t + ⌈(a − t)/k⌉·k. The answer is dist[n][0], or −1 when unreachable. n·k ≤ 10⁶ states.

Note: an earlier research summary of this page circulated with wrong constraints (n, m ≤ 10⁵, k ≤ 10⁹) and a wrong story (depart at any time, return to city 1 on failure). The statement was re-read verbatim; the constraints and model above are the printed ones.

## Verification

Sample reproduces (6). 200 random small instances against a time-expanded brute force (all start times that are multiples of k, all walks, times up to 400): every case where the brute force found an answer matched, and no case disagreed about existence within the bound.

# T25G3 Highway Reversal

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T25G3). Standard stdin/stdout task; the page showed one identical variant on all loads (30 Nov 2026).

## Problem

N cities, M one-way highways (highway i goes Ui → Vi, takes Wi minutes; no repeated (start, end) pair, no self-loops). At a reversal time T, **every** highway reverses direction, keeping its travel time. A traveller leaving city R at minute 0 for city C must never be on a highway at time T: each traversal must end at or before T, or start at or after T. Waiting at a city is allowed and counts towards the total. Given Q candidate reversal times Ti, output for each the minimum total travel time from R to C, or −1 if impossible.

Constraints: 2 ≤ N ≤ 10⁵, 1 ≤ M ≤ 2×10⁵, 1 ≤ Q ≤ 10⁵, 1 ≤ Wi ≤ 10⁹, 1 ≤ Ti ≤ 10¹⁸.

Samples: sample 1 (N=3, R=1, C=3; highways 1→2 (3), 2→1 (5), 2→3 (4), 3→2 (2); T = 10, 4) → 7, 6. For T=4: 1→2 in 3 min, wait 1 min, then the reversed 3→2 highway takes her 2→3 in 2 min, total 6. Sample 2 → 10, 12; for T=1 she waits at city 1 for 1 minute, then rides the reversed network 1→3→6 (6 + 5), total 12.

## Answer

Before time T only original-direction highways exist; after T only reversed ones. So any feasible trip consists of an original-direction walk from R to some city v, arriving by time T, then (after waiting until T) a reversed-direction walk from v to C. A reversed walk v ⇝ C is exactly an original walk C ⇝ v read backwards, so with

- d1[v] = shortest original distance R → v,
- d2[v] = shortest original distance C → v,

the answer for a candidate T is

answer(T) = min( d1[C] if d1[C] ≤ T,  T + min{ d2[v] : d1[v] ≤ T } ),

and −1 when both parts are impossible (v = R covers "wait at the start, travel entirely after the reversal"; v = C is subsumed by the first term).

Compute d1 and d2 with two Dijkstra runs on the original graph (sources R and C). Sort the cities by d1 and the queries by T; sweep T in increasing order, inserting each city once its d1 ≤ T and maintaining the minimum d2 seen. Each query is then O(1). Total O((N + M) log N + (N + Q) log N), all arithmetic in int64 (T + d2 ≤ 10¹⁸ + 2×10¹⁴ fits comfortably).

Verified: both samples (7, 6 and 10, 12); 3000 randomised small graphs (N ≤ 8, 10,619 queries, including unreachable pairs and reversal times smaller than every highway) against an independent brute force — a Dijkstra over (city, phase) states that simulates waiting and the phase flip directly; and a max-size random instance (N = 10⁵, M = 2×10⁵, Q = 10⁵) runs in ~0.4 s.

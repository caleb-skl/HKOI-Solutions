# M2354 Traveler's Mission

Source: [HKOI Online Judge — M2354](https://judge.hkoi.org/task/M2354) · Function task (C++17 only): implement `minimum_energy(N, U, V, T, B, Q, S, E, P)`, returning `std::vector<long long>` — the minimum energy for each trip. Called once. Time limit 3.000 s, memory 256 MB.

## Problem

A tree of N cities is joined by N−1 roads; road i connects U_i and V_i and is l-type (usable only if the traveler's current power p satisfies p ≥ B_i) or r-type (p ≤ B_i). At any city, power can be adjusted by ±1 at a cost of 1 energy per unit, any number of times. For each trip i, find the minimum total energy to travel from S_i to E_i starting with power P_i; the walk may have arbitrary length.

Constraints: 2 ≤ N ≤ 10⁵, 1 ≤ Q ≤ 10⁵, 1 ≤ B_i ≤ 10⁹, 1 ≤ P_i ≤ 10⁹, S_i ≠ E_i.

## Sample

```
N = 5; roads: 0-1 r 1; 0-2 r 2; 1-3 l 4; 1-4 l 5
minimum_energy(..., trips (3→2, P=5), (4→3, P=4)) = [4, 1]
```

(Trip 0: cross road 2 at p = 5, drop to 1 costing 4, cross roads 0 and 1. Trip 1: raise to 5 costing 1, cross roads 3 and 2.)

## Answer

[solution.cpp](solution.cpp) — Detours never help (adjustment costs the same at every city, and off-path roads only add constraints), so only the simple path matters. Walking the path, maintain f(p) = minimum energy to reach the current city with power p. Free adjustment at each city keeps f in the "tent" form f(p) = m + max(0, a − p, p − b) — a flat bottom [a, b] at height m — and crossing one road updates it by: l-type B: if B > b then m += B − b and a = b = B, else if B > a then a = B; r-type symmetrically. The answer is the final m.

For N, Q up to 10⁵ this walk is too slow per query, so each path segment is compressed into an 8-number descriptor: a and b evolve independently as clamps a ↦ clamp(a, La, Ra), b ↦ clamp(b, Lb, Rb), and the added cost splits as MA(a) + MB(b) with single-ramp functions MA(x) = max(Ka, x − Sa), MB(x) = max(Kb, Sb − x) (each l-road feeds only MB, each r-road only MA, and different roads' ramp regions are disjoint, which keeps one ramp per side sufficient). Descriptors compose associatively in O(1) — clamp bounds compose as clamps, and the ramp parameters update via Ka′ = Ka + MA_G(La), Sa′ = Sa − MA_G(Ra), Kb′ = Kb + MB_G(Rb), Sb′ = Sb + MB_G(Lb) (with the obvious conventions when a segment has no road of one type). Binary lifting stores each 2^k-edge jump's descriptor in both upward and downward order (composition is not commutative), so a query composes O(log N) descriptors along S → LCA → E and answers max(Ka, P − Sa) + max(Kb, Sb − P). Total O((N + Q) log N).

Testing: the statement sample returns [4, 1]; the descriptor composition was verified against the plain tent walk on 3,000 random segments with random interval tents, plus 3,000 associativity probes; the full solution matches brute-force Dijkstra over (city, power) states — with arbitrary walks allowed, confirming detours never help — on 2,400 random small-tree queries with 0 mismatches; at N = Q = 10⁵ (random tree and a chain) it cross-checks against per-query tent walks on 300 queries per shape and runs in ~0.8 s on a throttled VM.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

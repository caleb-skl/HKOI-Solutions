# M2604 The Final Glimpse

Source: [HKOI Online Judge — M2604](https://judge.hkoi.org/task/M2604) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Psyche walks the polyline (0,0) = P₀, P₁, …, P_N at constant speed A. Cupid starts at the origin C seconds later and moves freely, but his speed depends on his current distance r from the origin: it is B_j on the zone R_j ≤ r < R_{j+1} (0 = R₁ < R₂ < … < R_K, R_{K+1} = ∞). Find the minimum possible distance between them over C ≤ t < t_end. N, K ≤ 2×10⁵; answer to 10⁻⁶.

Sample 1: N=2, K=1, A=10, C=4, P = (0,30), (100,40), B = [5] → `32.344380318` (= 5 + (15 + 150√3)/√101). The statement's sample explanation contains typos (Cupid's quoted coordinates are slightly off, "move himself away" contradicts the minimisation, and the B_i constraint is indexed by N instead of K); the sample output itself is exact under the reading below.

## Answer

[solution.cpp](solution.cpp). Since the speed field is radial, the fastest route to radius r is radial, taking ∫₀ʳ du/v(u); so Cupid's reachable set at time t is the disk of radius ρ(t − C), ρ piecewise linear with slopes B_j. The best distance at time t is max(0, |P(t)| − ρ(t − C)). Merging Psyche's segment boundaries with the zone boundaries gives O(N + K) intervals on which f(t) = |P(t)| − ρ(t − C) is convex; ternary-search each and take max(0, min f). Both samples reproduce to 1e-6, plus random cases against a fine time-grid search.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

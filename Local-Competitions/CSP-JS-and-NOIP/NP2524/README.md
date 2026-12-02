# NP2524 — 序列詢問 (query)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2524). Time limit 2.000 s, memory 512 MB. File I/O: read from query.in, write to query.out. (The problem statement is © China Computer Federation.)

## Problem

Given a_1..a_n (n ≤ 5×10⁴, |a_i| ≤ 10⁵) and q ≤ 1,024 queries (L_j, R_j): for each query, k_i is the maximum sum of a subarray containing position i whose length lies in [L_j, R_j]. Output per query the XOR over i of (i · k_i mod 2⁶⁴), with negative k_i reduced mod 2⁶⁴ (i.e. unsigned 64-bit arithmetic).

Sample: n=4, a = (2, 4, −5, 1), queries (1,2), (3,4), (1,4) → 18446744073709551603, 8, 4. (Query 1: k = (6, 6, −1, 1); query 3: k = (6, 6, 2, 2).)

## Answer

`solution.cpp` (C++17). With prefix sums P, k_i = max over u < i ≤ v with L ≤ v−u ≤ R of P_v − P_u, split by v. Case A (v ∈ [i, i+L−1]): D_v = P_v − min P_u over u ∈ [v−R, v−L] (monotone deque), then kA_i is a sliding-window maximum of D (deque again) — O(n). Case B (v ∈ [i+L, i+R−1]): sweep i = 1..n maintaining, for every v, V(v) = P_v − min_{u ∈ [max(v−R, 0), i−1]} P_u in a lazy segment tree over v (node stores max P_v in its range; a tag c means V := P_v − c). When u = i−1 enters the windows, a monotone stack of increasing P finds the windows whose minimum drops to P_{i−1}: their starts s lie in (λ, i−1], λ the previous position with P < P_{i−1}, which in v-coordinates is the range [from + R, i−1 + R] (from = λ+1), extended to v ∈ [1, R] when from = 0 since those windows clamp to start 0; a range assign V := P_v − P_{i−1} updates exactly those v. Then kB_i = range max of V over v ∈ [i+L, i+R−1]. Every pair (u, v) counted this way satisfies u ≤ i−1 < i ≤ v−L, so its length is automatically ≥ L, and ≤ R by the window start; conversely every Case-B pair is counted. O(n log n) per query.

Note the segment tree is over the right endpoint v (equivalently j = v − R ranging over [1−R, n−R]); restricting j to [0, n−R] would silently drop all pairs with v < R.

## Verification

Sample reproduces all three answers, including the mod-2⁶⁴ XOR for query 1. Brute-force checked on 500 random instances (n ≤ 40; including all-negative and all-zero arrays and the edge queries (1,1), (n,n), (1,n)): 0 mismatches. Performance caveat: the extreme corner n = 5×10⁴ with q = 1,024 arbitrary queries takes ≈ 23 s on a throttled shared VM (≈ 22 ms per query, dominated by Case B); the subtasks mostly separate large n from large q, but the full corner would likely exceed the 2 s limit.

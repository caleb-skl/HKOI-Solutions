# M25AD What's the Time, Mr. Fox?

Source: [HKOI Online Judge — M25AD](https://judge.hkoi.org/task/M25AD) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

On a track [0, L], N players start at 0 and Mr. Fox at L. Player i has pace A_i, where 1 ≤ A_1 < A_2 < … < A_N ≤ L and the gaps are non-increasing: A_{i+1} − A_i ≥ A_{i+2} − A_{i+1} (the sequence is concave). In each of Q scenarios, given speeds P < W (players / Mr. Fox), Mr. Fox first picks a **positive real number** U; every player walks to A_i·U. A player with A_i·U ≥ L has reached the destination and is safe. The rest run back to 0 at speed P while Mr. Fox runs back from L at speed W; a player is caught iff they reach 0 strictly after Mr. Fox, i.e. iff (PL/W) < A_i·U < L. Output the maximum number of players Mr. Fox can catch, over the choice of U, per scenario. (N, Q ≤ 2×10⁵.)

Sample: N=4, L=70, A=(1,2,3,4), (P,W)=(42,69) → 2 (U=22 catches players 2 and 3).

> Research note: a first research pass garbled this statement badly — it reported U as an integer in [1, 10⁹], missed the concavity condition, the A_N ≤ L bound and the P < W guarantee, and left the catch condition ambiguous. A focused second pass established the rules above; every one of the missed details is load-bearing (with integer U the answer genuinely differs — the integrality gap shows up in ~11% of small random cases — and without concavity the formula below fails).

## Answer

[solution.cpp](solution.cpp). With s = L/U and ρ = W/P > 1, player i is caught iff s/ρ < A_i < s. For a window whose largest element is A_m, the best s is just above A_m, catching #{i ≤ m : A_i·W > A_m·P}. As m grows by 1, the lower threshold A_m/ρ sweeps an interval of length (A_{m+1} − A_m)/ρ < A_{m+1} − A_m; by concavity that interval contains at most one A_i (two would form a gap smaller than the gap at position m, but gaps only shrink with index). So the catch count is non-decreasing in m, the optimum is m = N, and the answer is **N − #{i : A_i·W ≤ A_N·P}** — one binary search per scenario. Verified on the sample and against an exact rational-arithmetic brute force (scanning all critical window positions) on 500 random concave instances × 6 scenarios.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

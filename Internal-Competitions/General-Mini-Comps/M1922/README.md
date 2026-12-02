# M1922 Arduous Arbitrary Array Arithmetic

Source: [HKOI Online Judge — M1922](https://judge.hkoi.org/task/M1922) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB. Only one variant of the task page was observed across repeated loads in the research session; no second variant is known.

## Problem

Given a permutation P[1..N] of {1, …, N} and an array h[2..N], for each subarray P[l..r] of length at least two let M1(l, r) and M2(l, r) be its largest and second largest elements. Compute

Σ M1(l, r) × M2(l, r) × h[r − l + 1]  (mod 10^9 + 7)

over all subarrays of length at least two. (The statement guarantees P is generated uniformly at random; the solution below is exact for every permutation, so the guarantee is not needed.)

Input: N; a line with P[1..N]; a line with h[2..N]. Output the single integer sum.

Constraints: 2 ≤ N ≤ 10^5; 1 ≤ h[i] ≤ 1000 for 2 ≤ i ≤ N.

## Sample

Input:
```
4
4 1 3 2
1 10 100
```
Output:
```
1393
```
(The six subarrays contribute 4·1·1 + 4·3·10 + 4·3·100 + 3·1·1 + 3·2·10 + 3·2·1 = 4 + 120 + 1200 + 3 + 60 + 6 = 1393.)

## Answer

[solution.cpp](solution.cpp) — Sum over top-two *pairs* instead of subarrays. Every subarray has a unique pair of positions holding its two largest values. A pair (i, j), i < j, with m = min(P_i, P_j) can be the top two of a subarray iff every element strictly between them is < m. Activating positions in decreasing order of P (a `std::set` holds the already-active, larger elements), each newly activated position p forms a valid pair with the nearest active position on each side — any farther active position has a nearer, larger-than-m one in between — so there are at most 2N pairs.

For a valid pair, let L be the nearest position left of i with value > m and R the nearest position right of j with value > m; both are the active neighbours just outside the pair at the moment it is formed. The subarrays with exactly this top-two pair are l ∈ (L, i], r ∈ [j, R): A = i − L choices for l, B = R − j for r. With d = j − i + 1 the length is d + a + b for a ∈ [0, A), b ∈ [0, B), so the pair contributes P_i·P_j·Σ_{a,b} h[d + a + b]. The double sum has triangular weights w(s) = #{(a, b) : a + b = s} — rising s + 1, plateau min(A, B), falling A + B − 1 − s — and is evaluated in O(1) from prefix sums of h[t] and t·h[t] (each of the three segments is linear in s). Exact weights fit in 64-bit (≤ ~10^13); each pair's product is reduced mod 10^9 + 7 via `__int128`. Total O(N log N).

Testing: the sample matches exactly. An independent brute force (enumerate subarrays, track the two largest directly, exact big-integer arithmetic) agrees on 350 random permutations with N ≤ 60 and random h, on ascending, descending, bit-reversal and organ-pipe permutations up to N = 120, and on N = 2 edge cases — no mismatches. At N = 10^5 the solver runs in ~0.11 s (random permutation) and ~0.06 s (sorted), user time on this machine, well inside the limit for every input shape tested.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

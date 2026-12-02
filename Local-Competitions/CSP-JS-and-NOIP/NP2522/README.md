# NP2522 — 清倉甩賣 (sale)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2522). Time limit 1.500 s, memory 512 MB. File I/O: read from sale.in, write to sale.out. (The problem statement is © China Computer Federation.)

## Problem

Each candy i has original price a_i and is repriced to w_i ∈ {1, 2}. R buys greedily in decreasing ratio a_i/w_i (ties: larger a_i, then smaller index), taking a candy if he can still afford it. Count the pricings for which R's total equals the best total achievable under the SAME pricing (the sample note pins this per-pricing reading: w = (1,1,2) gives greedy 4 but optimum 5 and does not count). Multi-test input (first line c, t): Σn ≤ 5×10^4, n ≤ 5000, 1 ≤ m ≤ 2n−1; answer modulo 998244353.

## Answer

`solution.cpp` (C++20). Greedy fails iff some cost-2 item u, considered when the spent amount is exactly m−1 (a "critical" item), admits an improving swap against the cheapest cost-1 item(s) greedy took — one item when the final slack is 1, two when it is 0. Failing pricings partition by their first critical item u. Sorting by a descending (ties by index), with β = #{i : 2a_i > a_u}: the items preceding u in ratio order are exactly the cost-2 items before u in this order plus the cost-1 items in the first β positions, so u is first-critical iff t_A + o_B = m−1−α (α = u's position, t_A = cost-2 items before u, o_B = cost-1 items between u and β). Summing over the last cost-1 position ℓ ≤ β, the prefix assignments collapse to binomial coefficients (Vandermonde for ℓ in the middle region), and the suffix after β contributes the closed form G(v) = [v < a_u] + (2^{n−R0} − 1) with R0 = max(β, first position with a < a_u − v). O(n^2 log n) per case.

## Verification

The inline sample (a = 1, 3, 5; m = 2) gives 6. The characterisation was checked against brute force on 141,046 small instances (greedy vs DP optimum), the counting formula against full enumeration on 500 random instances, and this implementation against brute force on 120 random multi-case files.

# NP1922 — 劃分 (Partition)

Source: CSP-J/S & NOIP (Local Competitions), via the HKOI Online Judge (https://judge.hkoi.org/task/NP1922). Time limit 2.000 s, memory limit 256 MB. Standard input/output. (The problem statement is © HKOI.)

## Problem

Partition the sequence `a_1..a_n` into at least one contiguous segment so that the segment sums form a non-decreasing sequence, minimising the sum of the squares of the segment sums. `2 ≤ n ≤ 4×10⁷`, `1 ≤ a_i ≤ 10⁹`. If `type = 0` the array is given directly (for these test points the answer is at most `4×10¹⁸`). If `type = 1` the array is generated: `b_1, b_2` are given, `b_i = (x·b_{i−1} + y·b_{i−2} + z) mod 2^30` for `i ≥ 3`, and with `m ≤ 10⁵` intervals `(p_j, l_j, r_j)` (and `p_0 = 0`, `p_m = n`), `a_i = b_i mod (r_j − l_j + 1) + l_j` for `p_{j−1} < i ≤ p_j`. Output the minimum total cost as a single integer (it can have ~28 digits for `type = 1`).

### Samples

`5 0 / 5 1 7 9 9` → `247` (segments `{5,1}, {7}, {9}, {9}`). `10 0 / 5 6 7 7 4 6 2 13 19 9` → `1256` (segments `{5}, {6}, {7}, {7}, {4,6,2}, {13}, {19,9}`). The `type = 1` sample (`n = 10⁷`, parameters `123 456 789 12345 6789 3`, intervals `(2000000, 123456789, 987654321)`, `(7000000, 234567891, 876543219)`, `(10000000, 456789123, 567891234)`) → `4972194419293431240859891640`. (The judge page's text extraction truncates this sample's input at 15 tokens; the rendered page has all 17, and only those reproduce the output.)

## Answer

`solution.cpp` (C++17). Let `S` be the prefix sums and `dp[i]` the minimum cost for the prefix of length `i`; write `last[j]` for the last segment sum in an optimal partition of prefix `j` (among minimum-cost partitions, the one with the smallest last segment — a smaller last segment dominates a larger one at equal cost). Then `dp[i] = min { dp[j] + (S[i] − S[j])² : j < i, S[j] + last[j] ≤ S[i] }`. Two facts make this `O(n)`:

1. **Dominance.** If `b < j` and `lim[j] ≤ lim[b]` (where `lim = S + last`), then `j` is at least as good as `b` for every `x ≥ lim[b]`: the difference of the two quadratics is linear in `x` with negative slope, and it is `≤ 0` already at `x = lim[b]`. So `b` can be discarded the moment `j` is computed.
2. **Last feasible wins.** Discarding dominated candidates leaves a queue with strictly increasing `lim`, and the optimal predecessor of `i` is the *last* queue candidate with `lim ≤ S[i]` — a pointer that only moves forward finds it in amortised `O(1)`.

The array is consumed in one pass (for `type = 1` the `b_i` are generated on the fly and mapped through the current interval), so memory is just the candidate queue. All cost arithmetic is in `__int128`.

## Verification

All three samples reproduce, including the 28-digit `type = 1` output. The two facts above, and the full `dp`/`last` arrays, were checked against the `O(n²)` DP on thousands of random small cases (0 mismatches), and the compiled solution against brute force on 300 random `type = 0` and 60 random small `type = 1` inputs (0 mismatches). The `n = 10⁷` sample runs in about 1.7 s on the archive machine. (Two natural strengthenings are false, and worth recording: `lim` alone is *not* monotone in `j`, and the plain convex-hull-trick queue fails because a candidate removed by a crossing test can still be the unique feasible optimum — feasibility must be handled by the dominance rule, not by crossings.)

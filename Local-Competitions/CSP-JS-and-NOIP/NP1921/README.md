# NP1921 — Emiya家今天的飯 (Emiya's Meal Today)

Source: CSP-J/S & NOIP (Local Competitions), via the HKOI Online Judge (https://judge.hkoi.org/task/NP1921). Time limit 2.000 s, memory limit 256 MB. Standard input/output. (The problem statement is © China Computer Federation.)

## Problem

There are `n` cooking methods (rows) and `m` ingredients (columns); `a[i][j]` is the number of ways to make a dish with method `i` and main ingredient `j`. Choose a non-empty set of dishes, using each method at most once; a choice is weighted by the product of the `a[i][j]` of its dishes. A choice is valid if no ingredient is the main ingredient of more than `⌊k/2⌋` of its `k` dishes. Count the valid choices modulo `998244353`. Constraints: `1 ≤ n ≤ 100`, `1 ≤ m ≤ 2000`, `0 ≤ a[i][j] < 998244353` (the per-test-point bounds are printed on the judge page as an image; the largest points are `n = 100, m = 2000`).

### Samples

`2 3 / 1 0 1 / 0 1 1` → `3` (single dishes are all invalid; of the four two-dish pairs only the one using ingredient 3 twice is invalid). `3 3 / 1 2 3 / 4 5 0 / 6 0 0` → `190` (100 two-dish + 90 three-dish plans). The `5×5` sample with rows `1 0 0 1 1 / 0 1 0 1 0 / 1 1 1 1 0 / 1 0 1 0 1 / 0 1 1 0 1` → `742`.

## Answer

`solution.cpp` (C++17). Answer = total − Σ_j invalid_j, where total = Π_i (1 + rowsum_i) − 1 counts all non-empty plans and invalid_j counts plans where ingredient `j` is the main ingredient of strictly more than half of the dishes. Two different ingredients cannot both exceed half, so the invalid sets are disjoint and the subtraction is exact. For fixed `j`, a DP over rows tracks `d = (# dishes with ingredient j) − (# dishes with other ingredients)`: row `i` contributes a factor `1` (skip), `a[i][j]` (take `j`, `d += 1`) or `rowsum_i − a[i][j]` (take another ingredient, `d -= 1`). Then invalid_j = Σ_{d ≥ 1} dp[d]. Columns that are entirely zero are skipped. Time `O(m n²)`, memory `O(n)`.

## Verification

All three samples reproduce (3; 190; 742). Checked against direct enumeration of all row/ingredient assignments on 60 random small cases (`n ≤ 5`, `m ≤ 4`, values ≤ 3) — 0 mismatches. A maximum-size input (`n = 100, m = 2000`, random values) runs in about 0.2 s on the archive machine.

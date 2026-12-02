# NP2504 — 多邊形 (polygon)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2504). CSP-J 2025. Time limit 1.000 s, memory 512 MB. File I/O: read from polygon.in, write to polygon.out. (The problem statement is © China Computer Federation.)

## Problem

Given n stick lengths (3 ≤ n ≤ 5000, 1 ≤ a_i ≤ 5000), count the subsets of at least 3 sticks that can form a polygon: for every stick in the subset, twice its length is less than the subset's total length (equivalently, the sum exceeds twice the maximum). Subsets are distinguished by index set. **The statement gives no modulo** — and the count genuinely reaches ~2^5000 (e.g. all lengths 1, where every subset of size ≥ 3 works), so the answer is an exact integer with up to ~1500 digits.

## Answer

`solution.cpp` (C++20) with a hand-rolled arbitrary-precision unsigned integer (base 2^32; add, subtract, multiply). Sort the sticks and let each stick be the designated maximum (ties broken by index): its valid partners are exactly the subsets of earlier sticks whose sum exceeds it — a single earlier stick sums to at most the maximum itself, so the "at least 2 partners" condition is automatic. Subset-sum counts of the earlier sticks are kept in a DP capped at maxA (with an overflow bucket for sums above maxA, which are equivalent for every query). Sticks are queried in groups of equal value v with count c: the j-th stick of the group contributes C(j,0)·S + C(j,1)·(T−1) + (2^j − 1 − j)·T, where S is the number of earlier-group subsets with sum > v and T = 2^(#earlier sticks) — subsets using t ≥ 1 of the earlier same-value sticks need their earlier-group part to exceed v − tv, which for t = 1 means "nonempty" and for t ≥ 2 is automatic. The group's sticks are then folded into the DP one at a time.

## Verification

Both samples reproduced (9 and 6). 300 random small arrays match brute-force subset enumeration; the all-ones cases n = 60 and n = 500 match the closed form 2^n − 1 − n − C(n, 2) exactly (500-digit arithmetic). Runtime on n = 5000 random lengths: ~0.3 s locally.

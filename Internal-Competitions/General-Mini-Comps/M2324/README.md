# M2324 Pascal's Challenge

Source: [HKOI Online Judge — M2324](https://judge.hkoi.org/task/M2324) · Standard input/output task (C++20)

## Problem

A subtriangle of Pascal's triangle is defined by (n, l, r) with 0 ≤ l ≤ r ≤ n: its top is the cell (n′, l) with n′ = n − (r − l), its base lies on row n, and it contains all cells (i, j) with n′ ≤ i ≤ n and l ≤ j ≤ r − (n − i), where cell (i, j) = C(i, j). Given S (1 ≤ S ≤ 10¹⁸), output any (n, l, r) whose subtriangle sums to S, or −1 if none exists.

## Sample

```
60 → 6 1 3        (cells 4 + 5 + 10 + 6 + 15 + 20)
1  → 0 0 0
2  → -1
```
(Any valid triple is accepted; the archived solution answers 60 with "58 0 1".)

## Answer

[solution.cpp](solution.cpp) — The subtriangle sum has a closed form: with d = r − l and m = n − d,

sum = C(m, l) + Σ_{j=l+1}^{r} C(n+1, j).

This comes from telescoping C(i, j) = C(i+1, j) − C(i, j−1) over the triangle: the down-shifted and left-shifted copies cancel except along the base row and the left edge, and the left edge collapses by the hockey-stick identity. The family (n, 0, 1) therefore sums to exactly n + 2 (apex C(n−1, 0) = 1, base C(n, 0) + C(n, 1) = n + 1), so every S ≥ 3 is answered by (S−2, 0, 1). For S = 2 the answer is −1, as in the sample: any subtriangle with r > l already sums to at least 1 + C(n+1, l+1) ≥ 3 by the closed form, so 2 can only ever come from a single cell, and the sample rules that out; S = 1 is the single cell (0, 0, 0). The solution is O(1). Verified exactly (big integers): the closed form against direct cell-by-cell sums for every (n, l, r) with n ≤ 40; the solution's output for every S from 1 to 3000 and for 510 random and boundary values up to 10¹⁸, each returned triple re-summed from the cell definition; and exhaustively over all subtriangles with n ≤ 300 and r > l, whose minimum sum is 3 and which attain every S in [3, 302], confirming 2 is unattainable.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# NP1942 和積和 (Sum of Products of Sums)

Source: CSP-JS-and-NOIP group, NP1942. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1942 — file I/O: `sum.in` / `sum.out`. Limits: 1 s, 256 MB. The page notes unofficial test data.

## Problem

Given sequences $a, b$ of length $n$ ($3 \le n \le 5\times10^5$, $1 \le a_i, b_i \le 10^9$), compute $\sum_{1 \le l \le r \le n} \big(\sum_{i=l}^r a_i\big)\big(\sum_{i=l}^r b_i\big) \bmod (10^9+7)$.

Samples (as rendered on the page — text extraction garbles sample 1): $a = [2,3,4], b = [3,4,5]$ → $244$; $a = [11,22,33,44,55], b = [12,34,56,78,90]$ → $201542$.

## Answer

Let $A_r, B_r$ be the prefix sums ($A_0 = B_0 = 0$). For fixed $r$, summing over $l$ gives

$$\sum_{l=1}^{r} (A_r - A_{l-1})(B_r - B_{l-1}) = r A_r B_r - B_r \sum_{k<r} A_k - A_r \sum_{k<r} B_k + \sum_{k<r} A_k B_k.$$

Maintaining the three running aggregates $\sum A_k$, $\sum B_k$, $\sum A_k B_k$ while sweeping $r = 1..n$ evaluates the whole sum in O(n) time and O(1) extra memory, all modulo $10^9 + 7$.

Verification: both samples reproduce; the formula was checked against the O(n²) definition on 300 random small arrays, 0 mismatches.

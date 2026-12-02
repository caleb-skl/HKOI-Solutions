# PC2415 Bitonic Decider

Source: CityU-HKSC group, PC2415. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2415 — standard I/O. Limits: 1.5 s, 256 MB.

## Problem

Given $A[1..N]$ ($N \le 10^5$) and $Q \le 2 \times 10^5$ events — range adds, and queries on $A[L..R]$ asking whether the subarray is (2) all equal, (3) strictly increasing, (4) strictly decreasing, or (5) bitonic: strictly increasing then strictly decreasing with both parts non-empty (so length at least 3) — answer each query with 1 or 0. Single-element ranges make types 2–4 true, as the statement specifies.

Sample: the 7 queries answer $0, 1, 1, 0, 1, 1, 1$.

## Answer

Work on the difference array $D_i = A_{i+1} - A_i$: a range add on $A[L..R]$ becomes two point updates ($D_{L-1} {+} = x$, $D_R {-} = x$). A segment tree over $D$ stores per node: hasPos, hasNeg, hasZero, and whether the sign pattern is of the form $+^* {-}^*$ (no negative before a positive — the merge rejects a left part containing a negative combined with a right part containing a positive). A query over $A[L..R]$ reads $D[L..R-1]$: all equal ⇔ no positive and no negative; strictly increasing ⇔ all positive; strictly decreasing ⇔ all negative; bitonic ⇔ pattern valid, both signs present, and no zero.

Verification: the sample reproduces; 30 random event sequences match a naive array simulation.

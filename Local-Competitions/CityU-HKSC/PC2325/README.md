# PC2325 Walk of Love

Source: CityU-HKSC group, PC2325. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2325 — standard I/O. Limits: 2 s, 256 MB.

## Problem

An array $a$ ($N, Q \le 10^5$) supports point assignment, range assignment, and walk queries: a walk over $[l, r]$ scores each $a_i$ divided by the largest value seen so far in the walk, $\max(a_l, \dots, a_i)$; output the average score (tolerance $10^{-6}$).

Samples: walks on $[3,1,4,1,5]$ give 0.75, 0.75, then after $a_3 := 2$, 0.875; the second sample gives 1, 0.96875, 1.

## Answer

Square-root decomposition (block size 350). Each block precomputes its internal prefix maxima ("leaders", strictly increasing), prefix sums of $a$, and for each leader the walk sum of the block suffix starting at that leader. A middle block of a walk is then answered in $O(\log B)$ given the incoming maximum $x$: elements before the first leader exceeding $x$ contribute $(\text{their sum}) / x$, and the remainder is the precomputed leader suffix. The first and last partial blocks are scanned directly; range assignment uses a per-block lazy flag (a uniform block is answered in $O(1)$ and materialised only when partially updated).

Verification: both samples reproduce; 50 random small event sequences match naive simulation; an adversarial full-size test (ascending array, $10^5$ mixed events with half full-range walks) runs in about 0.9 s.

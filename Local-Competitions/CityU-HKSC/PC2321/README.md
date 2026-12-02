# PC2321 Daily Mission

Source: CityU-HKSC group, PC2321. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2321 — standard I/O. Limits: 1 s, 256 MB.

## Problem

Level $i$ is defeated iff some subset of the $N$ weapon powers ($N \le 2 \times 10^5$, $P_i \le 10^9$) sums to exactly $i$. Find the first level that cannot be defeated.

Samples: $\{1, 2, 4\}$ → 8; $\{2, 1, 1, 2, 6, 23\}$ → 13.

## Answer

The classic smallest unattainable subset sum: sort the powers ascending and maintain the reachable interval $[0, \mathrm{reach}]$ (initially just 0). If the next power exceeds $\mathrm{reach} + 1$, then $\mathrm{reach} + 1$ is unattainable and is the answer; otherwise it extends the interval, $\mathrm{reach} \mathrel{+}= P_i$.

Verification: both samples reproduce; 40 random small multisets match subset-sum enumeration.

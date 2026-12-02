# NP1311 轉圈遊戲 (Circle Game)

Source: CSP-JS-and-NOIP group, NP1311. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1311 — file I/O: `circle.in` / `circle.out`. Limits: 1 s, 128 MB.

## Problem

$n$ children (numbered $0 \dots n-1$) sit at positions $0 \dots n-1$ of a circle, child $i$ initially at position $i$. Each round, everyone moves $m$ positions clockwise. After $10^k$ rounds ($k$ up to $10^9$, $n < 10^6$), at which position is child $x$?

Sample: $n = 10$, $m = 3$, $k = 4$, $x = 5$ gives 5 (the displacement $3 \times 10^4 = 30000$ is a multiple of 10).

## Answer

The position is $(x + m \cdot 10^k) \bmod n$; compute $10^k \bmod n$ by fast modular exponentiation and combine. $O(\log k)$.

Verification: the sample reproduces; 40 random instances matched Python's built-in modular power.

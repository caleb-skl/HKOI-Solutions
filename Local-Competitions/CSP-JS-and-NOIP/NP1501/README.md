# NP1501 金幣 (Coins)

Source: CSP-JS-and-NOIP group, NP1501. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1501 — file I/O: `coin.in` / `coin.out`. Limits: 1 s, 128 MB.

## Problem

A knight is paid in blocks: 1 coin per day for 1 day, then 2 coins per day for 2 days, then 3 per day for 3 days, and in general $N$ coins per day for $N$ consecutive days. Given $K \le 10000$, compute the total coins received over the first $K$ days.

Samples: $K = 6$ gives $1 + 2 + 2 + 3 + 3 + 3 = 14$; $K = 1000$ gives 29820.

## Answer

Find the largest $N$ with $N(N + 1)/2 \le K$. The complete blocks pay $1^2 + 2^2 + \dots + N^2 = N(N + 1)(2N + 1)/6$, and the remaining $K - N(N + 1)/2$ days pay $N + 1$ coins each.

Verification: both samples reproduce.

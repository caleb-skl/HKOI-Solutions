# NP1621 組合數問題 (Binomial Coefficient Problem)

Source: CSP-JS-and-NOIP group, NP1621. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1621 — file I/O: `problem.in` / `problem.out`. Limits: 1 s, 512 MB.

## Problem

Given $t$ queries sharing one $k$, each with $n, m \le 2000$ ($t$ up to $10^4$), count for each query the pairs $(i, j)$ with $0 \le i \le n$ and $0 \le j \le \min(i, m)$ such that the binomial coefficient $C(i, j)$ is a multiple of $k$.

Samples: $(n, m) = (3, 3)$ with $k = 2$ gives 1 (only $C(2, 1) = 2$); with $k = 5$, $(4, 5)$ gives 0 and $(6, 7)$ gives 7.

## Answer

Build Pascal's triangle modulo $k$ up to the largest queried $n$, mark the entries that are $0 \bmod k$, and take a two-dimensional prefix sum over the $(i, j)$ grid (cells with $j > i$ are zero). Each query is then the rectangle sum over $i \le n$, $j \le m$, which counts exactly the pairs with $j \le \min(i, m)$. Precomputation $O(N^2)$, queries $O(1)$.

Verification: both samples reproduce; 40 random small instances (including $k = 100$) matched direct evaluation with exact binomial coefficients.

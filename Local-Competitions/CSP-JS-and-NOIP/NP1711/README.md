# NP1711 小凱的疑惑 (Xiao Kai's Confusion)

Source: CSP-JS-and-NOIP group, NP1711. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1711 — file I/O: `math.in` / `math.out`. Limits: 1 s, 256 MB.

## Problem

Two coin denominations $a$ and $b$ are positive coprime integers, with unlimited coins of each and no change given. Find the largest value that cannot be paid exactly, i.e. the largest integer not expressible as $ax + by$ with $x, y \ge 0$. The input guarantees such a value exists (so $\min(a, b) \ge 2$). Here $a, b \le 10^9$.

Sample: $3\ 7 \to 11$ (the unpayable values are $1, 2, 4, 5, 8, 11$).

## Answer

By the classical Frobenius coin theorem, for coprime $a, b$ the largest non-expressible value is $ab - a - b$. The program outputs exactly that, in 64-bit arithmetic.

Verification: the sample reproduces; 200 random coprime pairs with $a, b \le 60$ matched a brute-force reachability computation.

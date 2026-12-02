# NP1511 神奇的幻方 (Magic Square)

Source: CSP-JS-and-NOIP group, NP1511. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1511 — file I/O: `magic.in` / `magic.out`. Limits: 1 s, 128 MB.

## Problem

Construct the $N \times N$ magic square for odd $N$ ($1 \le N \le 39$) by the construction printed in the statement: place 1 in the middle of the first row; then for $K = 2, 3, \dots, N^2$, place $K$ one step up and one step right from $K - 1$ (wrapping around both edges), except that if $K - 1$ is in the top-right corner, or the up-right cell is already filled, $K$ goes directly below $K - 1$.

Sample: $N = 3$ gives
```
8 1 6
3 5 7
4 9 2
```
and $N = 1$ gives `1`.

## Answer

Simulate the rule directly: the candidate cell is $((r - 1) \bmod N, (c + 1) \bmod N)$; if it is occupied, use $((r + 1) \bmod N, c)$ instead. This single test covers all four cases in the statement, including the top-right corner, where the wrapped up-right cell is always the already-filled bottom-left corner in this construction.

Verification: both samples reproduce; for every odd $N \le 39$ the output was checked to be a permutation of $1..N^2$ with all rows, columns and both diagonals summing to $N(N^2 + 1)/2$.

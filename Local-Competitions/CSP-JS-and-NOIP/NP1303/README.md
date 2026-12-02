# NP1303 小朋友的數字 (Children's Numbers)

Source: CSP-JS-and-NOIP group, NP1303. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1303 — file I/O: `number.in` / `number.out`. Limits: 1 s, 128 MB.

## Problem

$n \le 10^6$ children hold numbers $a_i$ ($|a_i| \le 10^9$). Child $i$'s *characteristic value* is the maximum sum of a non-empty contiguous block within $a_1 \dots a_i$. Child 1's score is his characteristic value; each later child's score is the maximum, over all earlier children $j$, of (score$_j$ + characteristic$_j$). Output the maximum score over all children, keeping its sign, with its absolute value taken modulo $p$.

Samples: $1\ 2\ 3\ 4\ 5$ with $p = 997$ gives 21 (characteristics $1, 3, 6, 10, 15$; scores $1, 2, 5, 11, 21$); five $-1$'s with $p = 7$ gives $-1$ (scores $-1, -2, -2, -2, -2$).

## Answer

Characteristics are Kadane's running maximum subarray sum. Writing $T_i = \max_{j \le i} (\text{score}_j + \text{char}_j)$, each new score is exactly the previous $T$, so one pass maintains $T$ and the best score. Scores can reach about $10^{21}$ in magnitude ($n \cdot \max|\text{char}|$), beyond `int64`, so scores and $T$ are kept in `__int128`; the answer is $\max(\text{char}_1, T_{n-1})$, printed as its sign followed by $|\text{answer}| \bmod p$.

Verification: both samples reproduce; 60 random small instances matched an $O(n^3)$ direct computation of all characteristics and scores.

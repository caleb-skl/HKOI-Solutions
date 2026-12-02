# NP1932 次大值 (Second Maximum Value)

Source: CSP-JS-and-NOIP group, NP1932. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1932 — the page notes “此題使用非官方測試數據” (unofficial test data). File I/O: `second.in` / `second.out`. Limits: 1 s, 256 MB.

## Problem

Given an array $a$ of length $n$ ($n \le 2\times10^5$, $a_i \le 10^9$), let $S = \{a_i \bmod a_j : i \ne j\}$. Print the second-largest element of $S$, or $-1$ if $|S| < 2$.

Samples:

- $a = [4, 5, 5, 6]$ → $4$ (the remainders deduplicate to $\{0, 1, 2, 4, 5\}$)
- $a = [1, 1, 1, 1]$ → $-1$ ($S = \{0\}$)
- $a = [12, 3, 8, 5, 7, 20, 15]$ → $12$

(The page's input section allows $n \ge 1$ while its 100% subtask line says $n \ge 3$; the solution below handles every $n$.)

## Answer

Only the distinct values matter. Let them be $d_1 < d_2 < \dots < d_m$.

- Every $d_k$ with $k < m$ lies in $S$: take $a_i = d_k$ and $a_j = d_m$, then $a_i \bmod a_j = d_k$.
- No element of $S$ exceeds $d_{m-1}$: a remainder is smaller than its modulus; with modulus $d_m$ the remainder is either $0$ or the dividend itself ($\le d_{m-1}$), and with a smaller modulus it is at most $d_{m-1} - 1$. Hence $\max S = d_{m-1}$ (for $m \ge 2$).
- For the runner-up when $m \ge 3$: $d_{m-2} \in S$, and an element strictly between $d_{m-2}$ and $d_{m-1}$ must have modulus in $\{d_{m-1}, d_m\}$ (it is below its modulus); modulus $d_m$ only reproduces values of the array itself, leaving modulus $d_{m-1}$ with dividend $d_m$ as the sole extra candidate. So the answer is $\max(d_{m-2},\ d_m \bmod d_{m-1})$.
- When $m = 2$: $S = \{d_1,\ d_2 \bmod d_1\}$ (note $d_2 \bmod d_1 \in S$ also covers the value $0$ when $d_1 \mid d_2$), so the answer is $d_2 \bmod d_1$.
- When $m = 1$: $S = \{0\}$ (or empty if $n = 1$), answer $-1$.

Sort, deduplicate, apply the case split: $O(n \log n)$.

Verification: all three samples reproduce; the formula was checked against a brute-force $O(n^2)$ enumeration of $S$ on 3,500 random arrays (small values with heavy duplication, and values up to $10^6$), 0 mismatches.

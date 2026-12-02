# NP1401 珠心算測驗 (Abacus Mental Arithmetic Test)

Source: CSP-JS-and-NOIP group, NP1401. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1401 — file I/O: `count.in` / `count.out`. Limits: 1 s, 128 MB.

## Problem

Given a sequence of $n$ integers ($3 \le n \le 100$, each at most 10000), an element is a "good number" if it equals the sum of two other elements of the sequence. Count the good numbers. The statement's own note fixes the key point: $1 + 1 = 2$ does not make 2 good when the sequence contains only one 1 — the two summands must sit at two distinct positions, both different from the target's position.

Sample: $1\ 2\ 3\ 4$ has two good numbers (3 = 1 + 2 and 4 = 1 + 3).

## Answer

Direct $O(n^3)$ check: for each position $k$, test all pairs of distinct positions $i < j$, both different from $k$, for $a_i + a_j = a_k$, and count the positions that succeed. (Counting is per position; with distinct values — as in the original problem's data — this coincides with counting distinct good values.)

Verification: the sample reproduces; 100 random small sequences matched an independently written check.

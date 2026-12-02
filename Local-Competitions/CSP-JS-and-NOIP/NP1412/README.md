# NP1412 聯合權值 (Joint Weight)

Source: CSP-JS-and-NOIP group, NP1412. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1412 — file I/O: `link.in` / `link.out`. Limits: 1 s, 128 MB.

## Problem

A tree has $n \le 2 \times 10^5$ vertices with weights $W_i \le 10^4$. Every ordered pair $(u, v)$ at distance exactly 2 produces a joint weight $W_u \times W_v$. Output the maximum joint weight, and the sum of all joint weights modulo $10007$.

Sample: the chain $1-2-3-4-5$ with weights $1, 5, 2, 3, 10$ gives `20 74` (pairs $(1,3), (2,4), (3,1), (3,5), (4,2), (5,3)$ with products $2, 15, 2, 20, 15, 20$).

## Answer

Distance-2 pairs are exactly the pairs of distinct neighbours of a common vertex $v$. For each $v$ with neighbour weights $w_1, \dots, w_d$, the ordered pairs through $v$ contribute $(\sum w)^2 - \sum w^2$ to the total, and the largest product through $v$ is the product of its two largest neighbour weights. Summing the contributions modulo $10007$ (each computed modularly to avoid overflow) and tracking the maximum gives an $O(n)$ algorithm.

Verification: the sample reproduces; 60 random small trees matched BFS computation of all pairwise distances.

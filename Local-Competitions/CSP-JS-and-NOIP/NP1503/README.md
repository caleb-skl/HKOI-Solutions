# NP1503 求和 (Summation)

Source: CSP-JS-and-NOIP group, NP1503. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1503 — file I/O: `sum.in` / `sum.out`. Limits: 1 s, 128 MB.

## Problem

A strip of $n \le 10^5$ cells is coloured ($\text{color}_i$) and numbered ($\text{number}_i \le 10^5$). A special triple $(x, y, z)$ has $x < y < z$ in arithmetic progression ($y - x = z - y$) and $\text{color}_x = \text{color}_z$; its score is $(x + z) \times (\text{number}_x + \text{number}_z)$. Output the sum of all special triples' scores modulo $10\,007$.

Samples: the 6-cell strip from the statement scores 82 (triples $(1, 3, 5)$ and $(4, 5, 6)$); a 15-cell sample scores 1388.

## Answer

The middle index $y$ is constrained only to be the midpoint of $x$ and $z$ — its colour and number are irrelevant. So the triples are in bijection with pairs $(x, z)$, $x < z$, of the same colour and the same parity (so that the midpoint is an integer), and the total factorises per (colour, parity) class. For a class with count $cnt$, position sum $S_i$, number sum $S_v$ and position-times-number sum $S_{iv}$, the pairs contribute $(cnt - 2) \cdot S_{iv} + S_i \cdot S_v$: each element's $i \cdot v$ term appears in $cnt - 1$ pairs, and the cross terms $x \cdot v_z + z \cdot v_x$ sum to $S_i S_v - S_{iv}$. Grouping by (colour, parity) gives an $O(n \log n)$ algorithm with all arithmetic reduced modulo $10\,007$.

Verification: both samples reproduce; 60 random small strips matched direct enumeration of all triples.

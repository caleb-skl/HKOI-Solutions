# NP1421 無線網絡發射器選址 (Wireless Network Transmitter Placement)

Source: CSP-JS-and-NOIP group, NP1421. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1421 — file I/O: `wireless.in` / `wireless.out`. Limits: 1 s, 128 MB.

## Problem

A city is a $129 \times 129$ grid of intersections. At $n \le 20$ given intersections there are public places (counts $k \le 10^6$). A transmitter with constant $d \le 20$ covers the axis-aligned square of side $2d$ centred on it, boundary included. Output the number of placements covering the most public places, and that maximum. The statement never says in words that the centre must be an intersection, but the count of schemes is finite only under that reading, and the statement's diagram shows the centre on an intersection; this solution follows it (as does the original problem).

Sample: $d = 1$ with places $(4, 4, 10)$ and $(6, 6, 20)$ gives `1 30` — only the centre $(5, 5)$ covers both.

## Answer

Try every one of the $129^2$ centres and sum the counts of the places within Chebyshev distance $d$; track the maximum and how many centres achieve it. At most $129^2 \cdot 20$ operations.

Verification: the sample reproduces; 30 random instances matched an independently written enumeration.

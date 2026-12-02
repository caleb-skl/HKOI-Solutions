# NP1313 貨車運輸 (Truck Transport)

Source: CSP-JS-and-NOIP group, NP1313. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1313 — **standard I/O** (unlike its sibling tasks, the page shows no file instruction). Limits: 1 s, 128 MB.

## Problem

$n \le 10^4$ cities are joined by $m \le 10^4$ undirected roads, each with a weight limit $z$. For each of $q \le 3 \times 10^4$ queries $(x, y)$, output the maximum load a truck can carry from $x$ to $y$ — the maximum, over all $x$–$y$ routes, of the minimum road limit along the route — or $-1$ if $x$ and $y$ are disconnected.

Sample: roads $1\!-\!2\ (4)$, $2\!-\!3\ (3)$, $3\!-\!1\ (1)$ give answers $3$ (via city 2), $-1$ (city 4 is isolated), $3$.

## Answer

The maximum bottleneck between any two vertices is attained on a maximum spanning tree: build a maximum spanning forest with Kruskal's algorithm, then answer each query with binary lifting that tracks the minimum edge on the path to the lowest common ancestor; vertices in different trees give $-1$. (A query with $x = y$ is not covered by the statement and does not occur in the original data; the code would print its initial sentinel $10^9$.)

Verification: the sample reproduces; 50 random small graphs matched a Floyd-style maximin relaxation over all pairs.

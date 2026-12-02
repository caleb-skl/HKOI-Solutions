# NP1722 寶藏 (Treasure)

Source: CSP-JS-and-NOIP group, NP1722. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1722 — file I/O: `treasure.in` / `treasure.out`. Limits: 1 s, 256 MB.

## Problem

There are $n \le 12$ treasure rooms and $m$ candidate roads with lengths. A sponsor opens one chosen room for free; every further road must lead to a room not yet dug, so the opened roads form a spanning tree rooted at the free room. Opening a road of length $L$ from a dug room $u$ costs $L \times K$, where $K$ is the number of rooms on the path from the root to $u$ inclusive — that is, $K$ equals the depth of the room the road reaches. Choose the root and the tree to minimise the total cost. (With $n = 1$ the answer is 0.)

Equivalently, the total cost is $\sum_{v \ne \text{root}} w(\text{parent}(v), v) \cdot \text{depth}(v)$.

Samples: two four-room instances give 4 and 5.

## Answer

Layered subset DP, run once per choice of root. $\mathrm{dp}[\text{mask}]$ is the minimum cost of having dug exactly the rooms of `mask` in complete layers. One phase extends `mask` by a whole new layer $T$: every $v \in T$ is charged $\text{phase} \times \min_{u \in \text{mask}} w(u, v)$, its cheapest road from the pre-layer set. This is exact: in any tree, charging each vertex by its depth with its parent replaced by the cheapest available neighbour of the earlier layers can only lower the cost, and any layered DP solution is realised by a tree whose depths are at most the phases used. With $n \le 12$ the $3^n$ subset enumeration per root and phase is small.

Verification: both samples reproduce; 120 random small graphs matched an exhaustive brute force over all parent assignments.

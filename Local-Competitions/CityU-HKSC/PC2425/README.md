# PC2425 Fast Traveller II

Source: CityU-HKSC group, PC2425. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2425 — standard I/O. Limits: 1 s, 256 MB.

## Problem

A graph on $N \le 10^5$ nodes with $M$ given bidirectional edges, plus teleportation from any node $x$ to any node $y$ costing $K \cdot (x \mathbin{\mathrm{op}} y)$, where op is bitwise AND ($S = 1$), XOR ($S = 2$) or OR ($S = 3$). Find the shortest travel time from node 1 to every other node.

Samples: (XOR, $K = 10$) → $20\ 10\ 45\ 40$; (OR, $K = 10$) → $30\ 10\ 50\ 50$; (AND, $N = 2$, no edges, $K = 1$) → $0$.

## Answer

All three teleport costs separate over bits: $K \cdot (x \mathbin{\mathrm{op}} y) = \sum_b \mathrm{cost}_b(x_b, y_b)$ with $\mathrm{cost}_b(1,1) = K 2^b$ and 0 otherwise for AND; $K 2^b$ unless both bits are 0 for OR; $K 2^b$ for differing bits for XOR. A layered mask graph realises this sum inside Dijkstra: state $(m, b)$ means bits below $b$ of $m$ are already the target's and bits from $b$ up are still the source's; the two transitions at layer $b$ fix bit $b$ to 0 or 1, paying $\mathrm{cost}_b(\text{current bit}, \text{chosen bit})$. Entering at $(x, 0)$ from node $x$ and leaving from $(y, 17)$ to node $y$ (labels are $< 2^{17}$), the unique $(x, y)$ path costs exactly the teleport cost, and every gadget path is of this form — so Dijkstra over the given edges plus this implicit gadget (edges generated on the fly) gives the true distances. (A simpler one-layer mask graph undercharges for AND — a path can clear extra bits and transfer at a proper submask of $x \mathbin{\&} y$, even 0 — which is why the layered form is needed.)

Verification: all three samples reproduce; 75 random small instances (25 per operation) match Dijkstra on the complete teleport graph.

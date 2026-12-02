# PC2513 Defense

Source: CityU-HKSC group, PC2513. (The problem statement is © Hong Kong Olympiad in Informatics Organizing Committee, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PC2513 — standard I/O. Limits: 1 s, 256 MB.

## Problem

For each of $Q \le 5 \times 10^5$ independent waves with budget $X \le 10^{18}$: buy at most one protection level ($p \in \{0, \dots, N\}$, level $p \ge 1$ costs $A_p$, with $A$ strictly increasing; level 0 is free) and at most one trap level ($t \in \{0, \dots, K\}$, level $t \ge 1$ costs $2^{t-1}$; level 0 is free). Maximise the defensive power $p \cdot t$ subject to the total cost being at most $X$.

Sample: $A = 1, 5, 6$ gives 3 for $X = 6$ (protection 1 + trap 3, cost $1 + 4$) and 30 for $X = 1000$ (protection 3 + trap 10, cost $6 + 512$).

## Answer

Trap levels above 60 cost more than $2^{59} > 10^{18}$ and can never be afforded, so for each query it suffices to try every affordable trap level $t \le \min(K, 60)$ and pair it with the best affordable protection level, found by binary search in $A$; take the maximum product.

Verification: the sample reproduces; random small instances match full enumeration over all $(p, t)$ pairs.

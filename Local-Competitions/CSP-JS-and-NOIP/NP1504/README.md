# NP1504 推銷員 (Salesman)

Source: CSP-JS-and-NOIP group, NP1504. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1504 — file I/O: `salesman.in` / `salesman.out`. Limits: 1 s, 128 MB.

## Problem

A salesman enters a dead-end street with $N \le 10^5$ households; household $i$ is $S_i$ metres from the entrance ($S$ non-decreasing, $S_i < 10^8$) and pitching to it earns $A_i < 10^3$ fatigue, as does every metre walked. He visits exactly $X$ households and walks back out the same way, taking no unnecessary walking, so the walking cost is twice the distance of the farthest household visited. For each $X = 1..N$, output the maximum total fatigue.

Samples: $S = 1..5$, $A = 1..5$ gives $15, 19, 22, 24, 25$; $S = (1, 2, 2, 4, 5)$, $A = (5, 4, 3, 4, 1)$ gives $12, 17, 21, 24, 27$.

## Answer

For a fixed farthest household $j$, the best $X$ households are $j$ itself plus the $X - 1$ largest $A$ values among the first $j - 1$ households, scoring $2 S_j + A_j + \text{topSum}_{j-1}(X-1)$. The key observation is that most $j$ can be discarded: if a later household $j' > j$ has $A_{j'} \ge A_j$, then $j'$ dominates $j$ for every $X$ — it offers a superset of choosable households, $S_{j'} \ge S_j$, and at least as much pitching value. So only the **suffix maxima of $A$** can be the farthest household, and because $A_i < 1000$ there are at most 1000 of them. For each candidate, the prefix top-sum array is rebuilt from a running frequency table of the $A$ values in $O(N)$, for $O(1000 \cdot N)$ overall.

Verification: both samples reproduce; 120 random small instances matched brute-force enumeration over all household subsets.

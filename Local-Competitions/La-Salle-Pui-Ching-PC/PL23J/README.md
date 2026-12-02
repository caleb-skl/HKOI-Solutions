# PL23J Joining Two Trees

Source: La-Salle-Pui-Ching-PC group, PL23J. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL23J — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

Two trees are given: $T_1$ on vertices $1..N_1$ and $T_2$ on vertices $N_1+1..N_1+N_2$ ($2 \le N_1, N_2 \le 10^5$). Add exactly one edge between a vertex of $T_1$ and a vertex of $T_2$, forming a tree $T$. Over all choices of the edge, maximise the number of unordered vertex pairs in $T$ whose distance equals the diameter of $T$, and print that maximum.

Samples: two stars $K_{1,4}$ → `16` (join the centres; diameter 3, the $4 \times 4$ leaf pairs). A second sample (an 8-vertex tree joined to a 3-vertex path) → `6`.

## Answer

For a tree write $h(u)$ for the eccentricity of $u$, $f(u)$ for the number of vertices at distance $h(u)$ from $u$, $d$ for the diameter, $r = \lceil d/2 \rceil$ for the radius, and $P$ for the number of diametral pairs. Joining $u \in T_1$ to $v \in T_2$ gives cross diameter $H = h_1(u) + 1 + h_2(v)$ and joined diameter $D = \max(d_1, d_2, H)$. Counting diametral pairs by regime:

- If $H > \max(d_1, d_2)$: only cross pairs qualify, and a cross pair reaches $D$ only when both ends are farthest from the attachment points: count $= f_1(u) f_2(v)$.
- If $H = \max(d_1, d_2)$: the same cross count $f_1(u) f_2(v)$, plus $P_i$ for each tree whose own diameter equals $D$.
- If $H < \max(d_1, d_2)$: no cross pair can reach $D$ (their length is at most $H$), so the count is $P_1$ and/or $P_2$ of whichever tree attains the maximum diameter — independent of the chosen edge.

So the optimum is the maximum of: the base value $P_1 + P_2$ restricted to the larger diameter (available iff $r_1 + r_2 + 1 < \max(d_1, d_2)$, using centres), the best product $f_1(u) f_2(v)$ over pairs with $h_1(u) + h_2(v) \ge \max(d_1, d_2) - 1$, and the best such product over pairs with $h_1(u) + h_2(v)$ exactly $d_1 - 1$ (resp. $d_2 - 1$) plus the corresponding $P$ bonus when that tree's diameter dominates. Height-indexed maxima of $f$ (exact-height and suffix versions) make each case $O(N)$.

Per tree, $h(u) = \max(\text{dist}(u, A), \text{dist}(u, B))$ for diameter ends $A, B$. Every farthest vertex of any node is peripheral (its eccentricity equals $d$), so $f$ is computed by a rerooting DP that tracks, per node, the maximum distance to a peripheral vertex and how many attain it (merge = larger distance wins, ties add counts); $P = \tfrac12 \sum_{p \text{ peripheral}} f(p)$. All steps are linear.

Verification: both samples reproduce (16 and 6, matching the printed diametral-pair list). The regime analysis was prototyped and checked against brute force over all joins on 400 random tree pairs, and the C++ implementation against brute force on a further 300 random pairs plus path/star combinations, 0 mismatches. $N_1 = N_2 = 10^5$ paths, stars and random trees each run in well under half a second on the archive machine (the two-star answer $99999^2 = 9999800001$ is exact).

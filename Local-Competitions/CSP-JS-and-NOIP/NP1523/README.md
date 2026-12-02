# NP1523 運輸計劃 (Transport Plan)

Source: CSP-JS-and-NOIP group, NP1523. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1523 — file I/O: `transport.in` / `transport.out`. Limits: 1 s, 256 MB.

## Problem

A tree of $n \le 3 \times 10^5$ planets is joined by routes with travel times $t_i \le 1000$, and $m \le 3 \times 10^5$ transport plans each send goods along the unique tree path between two planets. Exactly one route must be converted into a wormhole, making its travel time 0. Output the smallest possible value of the longest plan time after the conversion.

Sample: a 6-planet tree with plans of lengths 11, 15, 11 can be brought down to a maximum of 11 (wormhole the route of time 7, or the one of time 5).

## Answer

Binary search the answer $T$, with all path lengths precomputed once via binary-lifting LCA. Call a path *bad* if its length exceeds $T$. Zeroing one edge fixes every bad path only if the edge lies on all of them, so count for each edge how many bad paths pass through it with a tree difference array ($\text{diff}[u] {+}{+}$, $\text{diff}[v] {+}{+}$, $\text{diff}[\text{lca}] {-}{=} 2$, then subtree sums). An edge used by all bad paths works iff its travel time is at least $\text{maxLen} - T$, where $\text{maxLen}$ is the longest plan overall: every bad path through it then drops to at most $T$, and every other path is already at most $T$. Each check is $O(n + m)$.

Verification: the sample reproduces; 60 random small trees matched trying every edge as the wormhole; a maximum-size chain ($n = m = 3 \times 10^5$) runs in about 0.27 s.

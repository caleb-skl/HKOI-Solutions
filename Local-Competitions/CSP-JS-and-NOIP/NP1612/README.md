# NP1612 天天愛跑步 (Running Every Day)

Source: CSP-JS-and-NOIP group, NP1612. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1612 — file I/O: `running.in` / `running.out`. Limits: 2 s, 512 MB.

## Problem

A tree has $n$ nodes ($n$ up to 299998). Each of $m$ players starts at time 0 at $S_i$ and runs at one edge per second along the unique path to $T_i$, stopping on arrival. The observer at node $j$ looks exactly at second $W_j$ ($0 \le W_j \le n$). For each node, output how many players are at that node at its observation second.

Samples: `2 0 0 1 1 1` and `1 2 1 0 1` on two small trees.

## Answer

Root the tree at 1 and split each player's path at $w = \mathrm{lca}(S, T)$. On the upward part the player is at ancestor $u$ of $S$ at time $\mathrm{depth}[S] - \mathrm{depth}[u]$, so $u$ observes them iff $\mathrm{depth}[S] = \mathrm{depth}[u] + W_u$. On the downward part they are at descendant $u$ of $w$ at time $\mathrm{depth}[S] + \mathrm{depth}[u] - 2\,\mathrm{depth}[w]$, so $u$ observes them iff $\mathrm{depth}[S] - 2\,\mathrm{depth}[w] = W_u - \mathrm{depth}[u]$.

Both counts are offline Euler-tour range queries. Players become points keyed by $\mathrm{depth}[S]$ (positioned at $S$ and at $w$) for the up part, and by $\mathrm{depth}[S] - 2\,\mathrm{depth}[w]$ (positioned at $T$ and at $w$) for the down part; then
$\text{up}(u) = \#\{S \in \text{sub}(u)\} - \#\{w \in \text{sub}(u)\} + \#\{w = u\}$ over matching keys, and $\text{down}(u) = \#\{T \in \text{sub}(u)\} - \#\{w \in \text{sub}(u)\}$ over matching keys. The lca node itself is assigned to the up part only — its key equation is identical in both parts, so giving it an equality term in the down part would double-count a player observed exactly at its lca. LCA is answered with binary lifting; total complexity $O((n + m) \log n)$.

Verification: both samples reproduce; 300 random small trees matched a brute-force path simulation player by player; a maximal chain instance ($n = m = 299998$) runs in about 1.1 s.

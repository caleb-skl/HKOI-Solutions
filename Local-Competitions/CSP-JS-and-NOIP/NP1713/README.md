# NP1713 逛公園 (Visiting the Park)

Source: CSP-JS-and-NOIP group, NP1713. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1713 — file I/O: `park.in` / `park.out`. Limits: 3 s, 512 MB.

## Problem

In a directed graph with $N$ nodes, $M$ edges and non-negative weights, count the distinct routes (walks — vertices may repeat) from node 1 to node $N$ whose length is at most $d + K$, where $d$ is the shortest 1→$N$ distance. Output the count modulo $P$, or $-1$ if there are infinitely many such routes. Up to $T$ test cases; $N \le 10^5$, $M \le 2 \times 10^5$, $K \le 50$ (the page states no bound for the edge weights or for $P$).

Sample: the first case has $d = 3$ and exactly 3 qualifying routes; the second has a zero-weight 2-cycle on the route, giving $-1$.

## Answer

Run Dijkstra from 1 and from $N$. For an edge $a \to b$ of weight $c$, define its **reduced cost** $\hat c = \mathrm{dist1}[a] + c - \mathrm{dist1}[b] \ge 0$. The reduced costs telescope along any walk, so a walk from 1 to $N$ has length exactly $d + \sum \hat c$: qualifying walks are precisely those with total reduced cost at most $K$. Count them by DFS with memoisation over states $(v, s)$ — $v$ the current node, $s$ the remaining budget — with $F(v, s) = [v = N] + \sum_{a \to b,\ \hat c \le s} F(b, s - \hat c)$. States that cannot reach $N$ within budget (minimum additional reduced cost $\mathrm{dist1}[v] + \mathrm{distN}[v] - d > s$) are pruned. A cycle in the reachable state graph — necessarily all-zero reduced cost — means infinitely many walks, and the answer is $-1$; the DFS detects it as a back edge. Note the recurrence deliberately lets walks pass through $N$ and leave again, as the statement's routes may: a zero cycle through $N$ itself is therefore also reported as $-1$.

Verification: the sample reproduces; 400 random small graphs (including zero-weight edges, unreachable targets and cycles through $N$) matched an independent state-graph brute force; a maximum-size instance runs in about 0.2 s.

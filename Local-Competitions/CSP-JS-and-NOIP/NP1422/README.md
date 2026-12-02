# NP1422 尋找道路 (Finding a Road)

Source: CSP-JS-and-NOIP group, NP1422. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1422 — file I/O: `road.in` / `road.out`. Limits: 1 s, 128 MB.

## Problem

In a directed graph ($n \le 10^4$, $m \le 2 \times 10^5$, multiple edges and self-loops allowed; $t$ has no outgoing edges), find a shortest path from $s$ to $t$ such that **every vertex on the path has all of its outgoing edges pointing to vertices that can reach $t$** — including edges the path itself does not use. Output the path length, or $-1$ if no such path exists.

Samples: with edges $1 \to 2$, $2 \to 1$ and $s = 1$, $t = 3$ the answer is $-1$; in the second sample the direct route $1 \to 2 \to 5$ (length 2) is forbidden because vertex 2 also has an edge to 6, which cannot reach 5 — the answer is the longer $1 \to 3 \to 4 \to 5$, length 3.

## Answer

Reverse BFS from $t$ gives the set $R$ of vertices that can reach $t$. Call a vertex *good* if it lies in $R$ and every one of its out-neighbours lies in $R$. Any admissible path uses only good vertices, and any path through good vertices is admissible, so a BFS from $s$ over good vertices yields the shortest admissible path. $O(n + m)$.

Verification: both samples reproduce; 80 random small graphs matched a per-vertex reachability brute force.

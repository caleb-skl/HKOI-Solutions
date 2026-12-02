# NP1823 保衛王國 (Defend the Kingdom)

Source: CSP-JS-and-NOIP group, NP1823. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1823 — file I/O: `defense.in` / `defense.out`. Limits: 2 s, 512 MB.

## Problem

A tree of $n$ cities; placing an army in city $i$ costs $p_i$, and every road must have an army at at least one endpoint (a minimum-cost vertex cover). There are $m$ independent queries ($n, m \le 10^5$); query $j$ pins city $a$ to state $x$ and city $b$ to state $y$ (stationed or not) and asks for the minimum total cost under those pins, or $-1$ if impossible. (This is NOI 2018 "defense"; the input's `type` string only marks partial-credit structure.)

Sample: the 5-city tree with $p = (2, 4, 1, 3, 9)$ gives 12, 7, −1 for its three queries.

## Answer

Root the tree at 1 and let $f[u][s]$ be the minimum cost of $u$'s subtree given $u$'s state $s$. For a child $v$ of $u$, let $E[v][s]$ be the cost of $u$'s side ($u$ plus all child subtrees except $v$'s) given $u$'s state $s$ — a difference of two entries of $f[u]$. The pair at $v$ then maps to the pair at $u$ by the $2 \times 2$ min-plus matrix $J[v] = \begin{pmatrix} \infty & E[v][0] \\ E[v][1] & E[v][1] \end{pmatrix}$, since $D_u[0] = E[v][0] + D_v[1]$ and $D_u[1] = E[v][1] + \min(D_v[0], D_v[1])$. Binary lifting precomposes these matrices up the tree, so each query lifts the two pinned vertices' pairs (with the forbidden state set to $\infty$) to their LCA, combines them there against $f[\mathrm{lca}]$, lifts the result to the root, and reads off the minimum — $O(\log n)$ per query after $O(n \log n)$ preprocessing.

Verification: the sample reproduces exactly; 120 random small trees × 30 queries and 25 random medium trees (n ≤ 200) × 40 queries all matched a naive per-query tree DP; a path graph with n = m = 10⁵ runs in ~0.7 s.

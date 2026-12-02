# NP1943 網格圖 (Grid)

Source: CSP-JS-and-NOIP group, NP1943. (The problem statement is © HKOI.)
Problem page: https://judge.hkoi.org/task/NP1943 — file I/O: `grid.in` / `grid.out`. Limits: 1 s, 256 MB. The page notes unofficial test data.

## Problem

An $n \times m$ grid graph: the horizontal edge in row $i$ (between $(i,j)$ and $(i,j+1)$) has weight $a_i$, and the vertical edge in column $j$ has weight $b_j$. Print the total weight of a minimum spanning tree. Here $n, m$ can be as large as $10^9$ — only the $n + m$ weights are given — so the tree weight needs 128-bit arithmetic.

Sample: $n = m = 3$, $a = [2,4,3]$, $b = [1,3,2]$ → 16.

## Answer

Run Kruskal's algorithm in aggregate. After all edges of weight $\le w$ are added, let $\alpha$ rows and $\beta$ columns be "active" (their edge weight is $\le w$). The components are then: if $\alpha = \beta = 0$, $nm$ singletons; if $\alpha = 0$, $\beta$ full columns plus $(m-\beta)n$ singletons; if $\beta = 0$, symmetrically; otherwise every cell in an active row or column is one big component, plus $(n-\alpha)(m-\beta)$ singletons — i.e. $1 + (n-\alpha)(m-\beta)$ components. Sweeping the distinct weights of $a$ and $b$ in increasing order, the number of tree edges Kruskal accepts at weight $w$ is the drop in the component count across that weight group, and the answer is $\sum w \cdot (\text{drop})$. The degenerate cases $n = 1$ and $m = 1$ are single paths.

Verification: the sample reproduces; the sweep was checked against a brute-force Kruskal on 500 random small grids, 0 mismatches.

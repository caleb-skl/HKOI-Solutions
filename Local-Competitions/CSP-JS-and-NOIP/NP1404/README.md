# NP1404 子矩陣 (Submatrix)

Source: CSP-JS-and-NOIP group, NP1404. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1404 — file I/O: `submatrix.in` / `submatrix.out`. Limits: 1 s, 128 MB.

## Problem

From an $n \times m$ positive-integer matrix ($n, m \le 16$), choose $r$ rows and $c$ columns; their intersections, in the original order, form an $r \times c$ submatrix. Its score is the sum of $|a - b|$ over all horizontally and vertically adjacent pairs in the submatrix. Output the minimum possible score.

Samples: a $5 \times 5$ matrix with $r = 2$, $c = 3$ has minimum 6 (rows 4–5, columns 1, 3, 4); a $7 \times 7$ matrix with $r = c = 3$ has minimum 16 (rows 4–6, columns 2, 6, 7).

## Answer

Enumerate the chosen row set (transposing the matrix first if the column side has fewer combinations — the score is transpose-symmetric). For a fixed row set $R$, each column $j$ carries a vertical cost $\text{colCost}[j] = \sum |a[p][j] - a[q][j]|$ over consecutive chosen rows, and each column pair $(s, t)$ a horizontal cost $\text{pairCost}[s][t] = \sum_{i \in R} |a[i][s] - a[i][t]|$. Choosing the $c$ columns is then a DP over columns in increasing order: $dp[t][j] = \text{colCost}[j] + \min_{s < j} (dp[t-1][s] + \text{pairCost}[s][j])$. Worst case about $\binom{16}{8} \cdot 16^2 \cdot 8 \approx 2.6 \times 10^7$ operations.

Verification: both samples reproduce (confirming the printed optima are truly minimal); 40 random small matrices matched enumeration over all row and column subsets.

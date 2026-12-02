# NP1312 火柴排隊 (Match Queue)

Source: CSP-JS-and-NOIP group, NP1312. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1312 — file I/O: `match.in` / `match.out`. Limits: 1 s, 128 MB.

## Problem

Two columns each hold $n \le 10^5$ matches, heights distinct within each column. The distance between the columns is $\sum_i (a_i - b_i)^2$. Adjacent matches within a column may be swapped. Output the minimum total number of adjacent swaps (across both columns) needed to reach a pair of columns whose distance is minimal, modulo $99,999,997$.

Samples: columns $2\,3\,1\,4$ and $3\,2\,1\,4$ need 1 swap (distance 0); columns $1\,3\,4\,2$ and $1\,7\,2\,4$ need 2 swaps (minimum distance 10).

## Answer

By the rearrangement inequality the distance is minimised exactly when equal ranks are paired (k-th smallest with k-th smallest). Write both columns as rank sequences $A$ and $B$. Reaching a common rank sequence $\sigma$ costs $d(A, \sigma) + d(B, \sigma)$ adjacent swaps, where $d$ is the Kendall tau distance; by the triangle inequality the minimum over $\sigma$ is $d(A, B)$ itself, attained at an endpoint. That distance is the inversion count of $A$ with each element replaced by its position in $B$, counted in $O(n \log n)$ with a Fenwick tree.

Verification: both samples reproduce; on 25 random small instances the answer matched a brute force that enumerates *every* common target sequence $\sigma$ and sums BFS-computed Kendall distances — confirming the endpoint minimum in each case. (Two "number of methods" sentences that appeared in one text extraction of the judge page are not on the rendered page and are not part of the problem.)

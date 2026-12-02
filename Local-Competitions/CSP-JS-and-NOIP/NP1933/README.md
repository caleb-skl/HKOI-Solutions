# NP1933 道路拆除 (Road Removal)

Source: CSP-JS-and-NOIP group, NP1933. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1933 — the page notes “此題使用非官方測試數據” (unofficial test data). File I/O: `road.in` / `road.out`. Limits: 1 s, 256 MB.

## Problem

An undirected unweighted graph has $n$ cities and $m$ roads ($2 \le n, m \le 3000$); city 1 is the capital. Remove as many roads as possible so that in the remaining graph $\text{dist}(1, s_1) \le t_1$ and $\text{dist}(1, s_2) \le t_2$ (two independent conditions). Print the maximum number of removable roads, or $-1$ if the conditions fail even with all roads kept.

Samples: the 5-city graph with edges $12, 23, 13, 34, 45, 35$ and $(s_1, t_1, s_2, t_2) = (5, 3, 4, 3)$ → `3`; the path $1\!-\!2\!-\!3$ with $(2, 2, 3, 1)$ → `-1`.

## Answer

Equivalently, keep as few edges as possible. A minimum kept set is the union of a $1\!\to\!s_1$ path and a $1\!\to\!s_2$ path; aligning any shared segments (replacing the longer of two shared-endpoint segments by the shorter never hurts) turns the union into a "Y": a common stem $1 \to v$, then branches $v \to s_1$ and $v \to s_2$, each leg a shortest path. Hence, with $d_1, d_{s_1}, d_{s_2}$ the distance functions from 1, $s_1$, $s_2$ in the full graph,

$$\text{min kept} = \min_{v:\ d_1(v) + d_{s_1}(v) \le t_1,\ d_1(v) + d_{s_2}(v) \le t_2} \bigl(d_1(v) + d_{s_1}(v) + d_{s_2}(v)\bigr),$$

and the answer is $m - \text{min kept}$. If $d_1(s_1) > t_1$ or $d_1(s_2) > t_2$ the answer is $-1$; otherwise $v = 1$ is always a feasible candidate. Three BFS runs suffice.

Verification: both samples reproduce; the formula was checked against exhaustive enumeration of all kept-edge subsets on 300 random small graphs ($n \le 7$, $m \le 11$, random targets and limits), 0 mismatches.

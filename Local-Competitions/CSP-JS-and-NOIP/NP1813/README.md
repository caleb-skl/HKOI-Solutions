# NP1813 賽道修建 (Track Construction)

Source: CSP-JS-and-NOIP group, NP1813. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1813 — file I/O: `track.in` / `track.out`. Limits: 1 s, 512 MB.

## Problem

A tree has $n$ junctions and $n-1$ roads with lengths $l_i$ ($n \le 50000$, $l_i \le 10000$). A *track* is a simple path; each road may be used by at most one track. Build exactly $m$ tracks so as to maximise the length of the shortest track, and output that maximum.

Samples: a 7-node tree with $m = 1$ → 31 (the diameter); a 9-node tree with $m = 3$ → 15.

## Answer

Binary search the answer $X$; `check(X)` greedily counts edge-disjoint paths of length $\ge X$ in one bottom-up pass (feasibility is monotone, and having $\ge m$ such paths is enough — any $m$ of them do). For each node, collect the child contributions (the child's open path length plus the connecting edge), then:

- a contribution $\ge X$ is already a complete track: count it and cut it;
- otherwise pair contributions through this node: repeatedly take the largest remaining value $r$ and pair it with the smallest partner $\ge X - r$ (each pair is one track). If $r$ has no partner, no pair at all is possible here (any two remaining values are $\le r$ and the larger is $< X - r$), so $r$ is passed up as this node's open path.

Pairing the largest with its smallest feasible partner is optimal: it preserves larger values for further pairs and for the upward path. $O(n \log n \log \text{total})$ overall.

Verification: both samples reproduce; 120 random small trees agreed with a brute force that enumerates all simple paths and all $m$-subsets of pairwise edge-disjoint ones.

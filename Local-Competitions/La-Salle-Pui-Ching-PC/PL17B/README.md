# PL17B — Bacteria Experiment

Source: La Salle–Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL17B). Time limit 1.500 s, memory 256 MB. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

The bacteria's initial form is a tree on N nodes (2 ≤ N ≤ 5×10^5). Every hour, an edge (x, y) is added whenever x and y share a neighbour in the previous hour's graph but are not yet adjacent. Output the number of hours until the graph is complete.

## Answer

`solution.cpp` (C++20). One hour replaces the graph by its square, so after t hours the edges are exactly the pairs at original distance ≤ 2^t (distance in the squared graph is ⌈dist/2⌉, inductively). The graph is complete iff 2^t ≥ diameter, so the answer is ⌈log₂(diameter)⌉ — 0 if the tree is already a single edge. The diameter is found with two iterative DFS sweeps in O(N).

## Verification

The sample (and the page's diagram, the same tree) gives diameter 3 → 2 hours. Random small trees match a direct simulation of the hourly process.

# S181 — Odd is Odd

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S181). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N plates in a cycle hold A_i nuggets. Moving one nugget from plate i to its left neighbour (i+1) costs C; to its right neighbour (i−1) costs D. Make every plate even with minimum total cost, or output −1. N ≤ 10^5.

## Answer

`solution.cpp` (C++20). A move toggles the parity of exactly two adjacent plates, so the set of toggled edges must be a T-join of the cycle graph (odd degree exactly at the odd plates). Toggling an edge costs C in one direction and D in the other, but orienting each T-join path uniformly from one odd endpoint to the other is always feasible with real nugget counts (odd plates hold ≥ 1 nugget; internal vertices keep net flow 0), so every toggled edge effectively costs w = min(C, D). On a cycle, a T-join restricted to an arc between consecutive odd plates is either empty or the whole arc (internal vertices need even degree), hence the join is one of the two alternating unions of arcs. If the number of odd plates is odd the answer is −1; if zero, 0; otherwise w × min(the two alternating arc-length sums). O(N).

## Verification

All 4 judge samples reproduced (12, 4, −1, 6). 60 random small instances match a Dijkstra search over the actual nugget-count state space, which also confirms the T-join reduction never violates nugget availability.

# NP2314 — 種樹 (tree)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2314). Time limit 1.000 s, memory 512 MB. File I/O: read from tree.in, write to tree.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

n ≤ 10⁵ plots form a tree. One plot is planted per day: plot 1 on day 1, and each later plot must be adjacent to an already planted one. A tree planted on plot i on day p grows on every day x ≥ p by max(b_i + x·c_i, 1) metres (x is the global day count). Find the minimum number of days T until every tree has reached height at least a_i. A plan finishing within 10⁹ days is guaranteed.

Sample: plots (a, b, c) = (12,1,1), (2,4,−1), (10,3,0), (7,10,−2) on the tree 1–2, 1–3, 3–4 → 5.

## Answer

`solution.cpp` (C++17). Two observations drive the solution:

1. **Planting orders are heap orderings.** The planted set is always connected and contains plot 1, so in a tree every plot must be planted after its parent on the path to plot 1 (a plot planted "through" a child would disconnect the set). Hence orders are exactly the linear extensions of the rooted tree.
2. **Deadlines + Lawler's algorithm.** For a candidate T, let d_i(T) be the latest day plot i can be planted while still reaching a_i by day T — computed from the suffix growth sum S_i(p, T) = Σ_{x=p}^{T} max(b_i + c_i x, 1), which is an arithmetic series (with a constant-1 tail when c_i < 0), evaluated in O(1) with __int128 and binary searched over p. Feasibility of unit tasks with deadlines and parent-before-child precedence is decided by Lawler's algorithm: schedule days n down to 1, each day placing an available plot (all children placed) with the largest deadline; if the largest available deadline is before the current day, T is infeasible.

Binary search then gives the smallest feasible T in [n, 10⁹].

## Verification

Sample reproduces (5, with the printed day-by-day explanation matching the model). 40 random small trees (n ≤ 7, mixed-sign c_i) against brute force over all heap orderings with day-by-day growth simulation: 0 mismatches.

# M1312 Priest John's Busiest Day

Source: [HKOI Online Judge — M1312](https://judge.hkoi.org/task/M1312) · Standard I/O.

## Problem

For each of N weddings, the i-th running from S_i to T_i, Priest John must hold its ceremony for *more than half* of the wedding's duration, inside the wedding, with integral start and end times. Ceremonies cannot overlap, though one may end exactly when another begins. Decide whether all N ceremonies can be held (multiple test cases; N ≤ 1000, T_i ≤ 10000).

## Answer

[solution.cpp](solution.cpp). Ceremony i needs length at least need_i = ⌊(T_i − S_i)/2⌋ + 1, and exactly need_i is never worse. Since need_i exceeds half the window, every feasible ceremony strictly covers the window's midpoint (S_i + T_i)/2 — so two ceremonies can never share a midpoint, and in any feasible schedule the ceremonies must appear in increasing midpoint order: the order is forced. With the order fixed, placing each ceremony as early as possible (start = max(S_i, previous end)) minimises every completion time, so the check is: sort by S_i + T_i, reject equal midpoints, sweep with earliest placement and verify each end ≤ T_i.

An earlier deadline-ordered "place as late as possible" greedy was tried first and is *wrong* — it fails the second sample case ([1,5] and [4,6] is feasible as [1,4] + [4,6], but latest placement blocks it). The midpoint algorithm is validated against exact backtracking search on 400 random small cases (0 mismatches). Samples: → NO, YES.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

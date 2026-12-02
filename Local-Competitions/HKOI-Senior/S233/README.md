# S233 — Doctor String in the Coordinates of Madness

Source: HKOI (Senior), Local Competitions — https://judge.hkoi.org/task/S233 (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A string S of length N ≤ 10^5 over {U, D, L, R} describes a walk on the grid starting at (0, 0) (in the page's coordinates, R = (+1, 0) and U = (0, +1)). Two operations are available, each costing 1: rearrange the characters of S arbitrarily, or replace one character by another direction. For each of Q ≤ 10^5 query cells (X_i, Y_i) ≠ (0, 0), find the minimum number of operations after which the walk never visits that cell.

## Answer

The answer is always 0, 1 or 2.

* 0 iff the original walk never visits the cell.
* If the cell is visited but is not the endpoint E: one operation always suffices. If the steps use both axes, a rearrangement avoids the cell — route the walk through a far corner of the bounding rectangle (going "out" along one monotone staircase and "back" along another, keeping one step in reserve so the corner itself is not forced), which can dodge any single cell other than E. If all steps are parallel to one axis, rearrangement may be powerless, but replacing the step that first reaches the cell by a perpendicular step moves the whole suffix off the line, which also works.
* If the cell is the endpoint E, rearrangement is useless (every ordering ends at E). A single replacement — changing step i from a to b — works iff the prefix before i avoids E and the shifted suffix avoids E; writing δ = step(b) − step(a), this is exactly: i ≤ firstIndex(E) and lastIndex(E − δ) < i. This is checked for all 12 ordered pairs (a, b) using first/last occurrence tables of the walk and the sorted position lists of each character. If no replacement works, two operations (one replacement to move the endpoint, plus a rearrangement of the new multiset, which uses both axes and can then dodge E) always suffice.

All queries are answered in O(log N) after an O(N) preprocessing of the walk.

Verified against an exact brute-force optimum (enumerating every reachable string with its true operation cost) for all strings up to length 4, 120 random strings of length 5 and 24 of length 6, over all query cells in range — 62,240 checks, no mismatches.

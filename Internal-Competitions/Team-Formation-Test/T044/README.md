# T044 A Bomb Too Far

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T044). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A tree of N ≤ 50,000 rooms; M of them are potential bomb locations. Output a room R maximising the sum of distances from R to all potential bomb locations, together with that sum S (any maximiser is accepted; S ≤ 2³¹ − 1 is guaranteed).

Sample: the 5-room tree 1–2, 4–2, 3–5, 3–2 with bomb locations 1, 5, 4 → `5 6`.

## Answer

Rerooting DP: a first pass computes for each node the number of marked nodes in its subtree and the sum of distances to them; a second pass derives each child's total from its parent's via S(child) = S(parent) + (total marked − 2 · subtree marked of child), since crossing the edge moves every marked node outside the subtree one step farther and every one inside one step closer.

Validation: the sample reproduces, and 80 random trees match all-pairs BFS distances. Nothing was submitted to the judge; solutions are written and tested locally only.

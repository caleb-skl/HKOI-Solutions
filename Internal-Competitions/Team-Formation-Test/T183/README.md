# T183 Exam Anti-Cheat

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T183). Output-only task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given N points with integer coordinates in [0, 1000] (sorted by x, then y) and V exam versions (letters A, B, …), assign each point a version so as to maximise the minimum Euclidean distance between two points sharing a version. There are 10 cases; each output is a single string of N letters. The page states no scoring formula, so the outputs simply maximise the bottleneck distance. The sample (7 points, V = 3) achieves √5.

## Answer

Two methods were used. For the four V = 2 cases the optimum is exact: a threshold t is feasible iff the graph with edges between points at distance² < t is bipartite, so binary search over t plus a BFS colouring gives the optimal bottleneck and a witnessing assignment (exam1: 2890, exam2: 15377, exam3: 1025, exam4: 17 — squared distances). For V ≥ 3 (graph colouring territory, NP-hard in general) the filed `solution.cpp` is a target-escalation simulated annealer over squared distances (all squared distances are integers): it minimises the penalty Σ (T − d²) over same-version pairs with d² < T, and whenever the penalty reaches zero it records the colouring and raises the target. Achieved minima (squared): exam5: 325, exam6: 1109, exam7: 3770, exam8: 445, exam9: 2341, exam10: 2722. Every filed output was re-verified with an independent checker (recomputing the true minimum same-version distance from the output strings). The annealer also reproduces the sample's optimal √5. Outputs are archived here only; nothing was uploaded to the judge.

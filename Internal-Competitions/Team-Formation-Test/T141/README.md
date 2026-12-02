# T141 Bytefest

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T141). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A tree of n cities (n ≤ 10^5) has roads with length l_i and happiness h_i (both ≤ 10^9). Each day of the festival one route (a path) is paraded, of total length at most m. Over the whole festival no city and no road may be paraded in more than once — the routes are pairwise vertex-disjoint ("even sharing a common city is not allowed"). Maximise the total happiness, the sum of h_i over all paraded roads.

Note on sources: the first research pass misstated this problem as edge-disjoint routes (which would give 26 on the sample, not 17). A screenshot-verified re-read confirmed the vertex-disjoint condition quoted above, the parameter name m, and the sample: n=6, m=10, roads 1-2 (6,10), 2-3 (1,2), 3-4 (4,4), 3-5 (5,3), 1-6 (6,9) → 17 (routes 4→3→5 and 2→1).

## Answer

Tree DP with Pareto frontiers. For each node v compute closed[v], the best total inside v's subtree when no route extends above v, and open[v], a frontier of Pareto-optimal pairs (d, g): a route passes through v and extends upward, d is its length from v down to its far end, and g is the best gain inside v's subtree under that condition. At v, every child u offers stubs (d = x + l_e, Δ = g + h_e − closed[u]) from its frontier points (x, g). At most one route touches v, so the options are: no stub (v unused or a route starts and ends at v), one stub whose route ends at v (needs d ≤ m), two stubs from different children paired through v (needs the lengths to sum to at most m — found for all stubs in O(S log S) with a length sort and prefix top-two deltas from distinct children), or one stub continuing upward into open[v]. Frontier points are pruned by dominance and by d ≤ m (a longer stub can never become feasible again). The answer is closed[root]. The worst case is quadratic on a path (frontiers can grow linearly), but dominance pruning keeps typical instances fast.

Validation: the sample reproduces (17), and the DP matches brute-force enumeration of edge subsets (valid iff maximum degree ≤ 2 and every component's total length ≤ m) on 400 randomised small trees. Nothing was submitted to the judge; solutions are written and tested locally only.

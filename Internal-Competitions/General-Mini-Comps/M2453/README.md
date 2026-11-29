# M2453 Adventure into the Unknown

Source: [HKOI Online Judge — M2453](https://judge.hkoi.org/task/M2453) · Function task (C++20): implement `adventure(N, M, U, V, T)`, returning an int64 array whose i-th entry is the answer for town i.

## Problem

A world has N towns (numbered 0 to N−1) and M bidirectional roads; road i joins towns U_i and V_i and has monster strength T_i. The graph is connected, and there may be several roads between the same pair of towns. The game runs as follows: you start at a town u; a target town v ≠ u is chosen; you fix the strength of your shield (a non-negative integer) in advance; monsters then appear on exactly one road segment, which is revealed only after the shield is chosen; finally you pick a route from u to v, and to cross the segment the monsters appeared on your shield must be at least that segment's T_i. The shield must be strong enough that you can reach v no matter which segment the monsters appear on. For each starting town u, find the sum, over all targets v ≠ u, of the minimum shield strength that guarantees reaching v.

Constraints: 2 ≤ N ≤ 3×10^5, N−1 ≤ M ≤ 3×10^5, 0 ≤ T_i ≤ 10^9.

## Sample

Call: `adventure(4, 4, U = [0, 1, 2, 1], V = [1, 2, 0, 3], T = [5, 7, 6, 3])`
Returns: `[3, 3, 3, 9]`

(Towns 0, 1, 2 form a cycle, so any single road segment among them can be avoided and they need shield 0 against each other; the only bridge is the road to town 3 with T = 3, so each of towns 0, 1, 2 needs shield 3 exactly when v = 3, and town 3 needs shield 3 against every target: 3 × 3 = 9.)

## Answer

[solution.cpp](solution.cpp) — Because the route is chosen after the monsters appear, a segment on a cycle can always be avoided; only bridges matter. For a pair (u, v) the minimum shield is the maximum T_e over the bridges whose removal separates u from v (0 if there is none): contract the 2-edge-connected components into the bridge tree, and the quantity is the maximum edge weight on the tree path. The solution finds bridges with an iterative lowlink DFS, contracts the components, and then needs, for every component, the sum over all towns of the bridge-tree path maximum. Writing f(u) = Σ_v maxedge(u, v) and W for the largest bridge weight, the layer-cake identity gives f(u) = N·W − G(u), where G(u) accumulates, over thresholds t, the size of u's component in the forest of bridge-tree edges of weight at most t. Processing the bridge edges in increasing order with a DSU, each merge of a set X at weight w contributes cnt(X)·(w − previous weight of X); a Kruskal reconstruction tree accumulates these contributions to the leaves in one DFS. Verified against the official sample above and against a naive implementation (bridges by edge removal, per-pair tree-path maxima) on 4,000 random small graphs plus edge cases — pure trees, a single cycle, parallel edges, self-loops and zero weights.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

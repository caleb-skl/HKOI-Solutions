# NP2423 — 樹的遍歷 (traverse)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2423). Time limit 1.000 s, memory 1024 MB. File I/O: read from traverse.in, write to traverse.out. (The problem statement is © China Computer Federation.)

## Problem

Given a tree on n ≤ 10⁵ vertices (T ≤ 10 cases; the input first line gives c and T), consider depth-first traversals of its line graph: start from a chosen edge, repeatedly move to an adjacent unmarked edge, backtracking when stuck. The moves form a spanning tree on the edge set ("new tree"). Given k distinguished key edges, count how many distinct new trees can arise from starting at any key edge, modulo 1,000,000,007.

Samples: tree with edges 12, 23, 24 and key {1} → 2; tree with edges 12, 13, 24, 25 and keys {1, 3} → 3.

## Answer

`solution.cpp` (C++17). Key steps:

1. A spanning tree of the line graph is a DFS tree from some start iff it is a union of Hamiltonian paths P_v, one on the edges incident to each vertex v — and *every* such combination is a spanning tree. A start edge s generates the tree iff for every v, the edge g_v(s) at v pointing toward s is an end of P_v. Hence a fixed start yields ∏_v (deg(v) − 1)! trees.
2. Inclusion–exclusion over key starts: with G_v(S) the set of directions from v toward S ⊆ K, N(S) = ∏_v (deg(v) − |G_v(S)|)!, which is 0 unless the edges of S lie on a common path. In the alternating sum over subsets with a fixed span, the inner subsets cancel (Σ (−1)^|S'| = 0), leaving only singletons and *consecutive* key pairs (no key edge on the path between them):

   answer = F · (|K| − Σ_pairs ∏_{v on the connecting segment} 1/(deg(v) − 1)), where F = ∏_v (deg(v) − 1)!.

3. Consecutive pairs are exactly the boundary pairs of the components of U ∖ {key edges}, where U is the minimal subtree spanning the key edges. Each component contributes a sum over boundary pairs of path products of 1/(deg − 1), computed by a tree DP (downward path-product sums E, pair totals with cross terms). Everything is O(n) per case.

## Verification

Both samples reproduce (2 and 3). The closed form was first checked in exact rational arithmetic against full DFS-execution enumeration on 120 random small trees with random key sets, and the C++ implementation against the same enumeration on 150 further random cases (n ≤ 8): 0 mismatches.

# T252 Sage's Shopping Spree

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T252). C++20 function task; template/grader zip `shopping.zip`.

## Problem

Implement `int minimum_trips(int N, int K, vector<int> A, vector<int> U, vector<int> V, vector<int> W)`. A tree on N nodes (N ≤ 10⁵) has one item per node; the sizes A form a permutation of 1..N. Edge j (between U[j] and V[j]) has a limit W[j] ∈ [1, N]. A trip starts at any node with an empty basket and walks along edges (revisiting allowed); crossing edge j is allowed only if every item currently in the basket has size ≤ W[j]. The item at a visited node may be picked up (or skipped); the basket only grows during a trip, and each trip must collect at least one item. Return the minimum number of trips needed to collect all items, or −1 if that minimum exceeds K.

Samples: (N=3, A=[3,1,2], edges 0–1 W=3, 0–2 W=2, K=1) → 1; (N=5, A=[2,3,4,1,5], edges 0–1 W=3, 0–2 W=4, 1–3 W=2, 1–4 W=1, K=2) → 2; the same tree with all W = 1 → minimum is 4 trips, so with K=2 the answer is −1.

## Answer

**One-trip characterisation.** A set S is collectable in a single trip iff, listing S in increasing order, every two consecutive sizes a < b satisfy: the minimum edge weight on the tree path between their nodes is ≥ a. Indeed, while the basket's largest item is a, only edges with W ≥ a may be crossed; conversely, if a feasible walk picks up two items of sizes a < b (in either order), the walk segment between those pickups is a path between their nodes using only edges of weight ≥ a, so the condition is necessary — and following the legs in increasing order shows it is sufficient. (Crossing with an empty basket is unconstrained, so the first item is free.) Hence a trip is exactly a chain in the poset a ≺ b iff a < b and pathmin(node[a], node[b]) ≥ a (transitivity follows from the tree path inclusion path(x,z) ⊆ path(x,y) ∪ path(y,z)), and the problem is a minimum chain decomposition of this poset.

**Reverse greedy.** Process sizes s = N down to 1, maintaining the DSU components of the subgraph of edges with W ≥ s (edges are inserted as s decreases). Call the smallest element of each chain built so far its *start*. Item s can be prepended to an existing chain iff the current component of node[s] contains a start: the successor q of s must lie in that component, and prepending s is safe because any r < s that could later be prepended to the old start can be prepended to s instead — path(node[r], node[s]) ⊆ path(node[r], node[q]) ∪ path(node[q], node[s]), whose edges are all ≥ r. If the component contains no start, s must begin a new chain. Only a per-component boolean "contains a start" is needed: prepending moves a start to node[s] inside the same component, and merges take the OR. The trip count is the number of times a new chain is started; return it, or −1 if it exceeds K.

Total complexity O(N α(N)) time and O(N) memory.

Verified: all three zip samples through the sample grader (1, 2, −1); the characterisation against a walk-level state-space brute force (position × basket subsets, set-partition DP) on 300 random trees with N ≤ 6 over all subsets; the greedy against an exact minimum chain cover (bipartite matching on the poset DAG) and the walk brute force on 300 trees with N ≤ 7, 3000 + 2000 (low-weight-skewed) trees with N ≤ 10, paths/stars/random trees with N ≤ 12, and 400 trees with N ≤ 14; plus 300 randomised end-to-end runs of the compiled solution against the matching reference including the K/−1 rule. Runtime at N = 10⁵ ≈ 0.05 s.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

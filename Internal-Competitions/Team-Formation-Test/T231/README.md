# T231 Facility Location

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T231). C++17 function task; template/grader zip `location.zip`.

## Problem

Implement `pair<long long, vector<int>> choose_locations(int N, int M, int K, vector<int> A, vector<int> B)`. There are N houses at sorted positions A (duplicates allowed) and M candidate facility sites B (strictly increasing). Choose exactly K of the sites to minimise the sum over houses of the distance to the nearest chosen site. Return the minimum total and one optimal set of K sites (any order). Scoring: 100% needs both the correct minimum and an optimal set; a correct minimum with an arbitrary array scores 80%.

Constraints: 1 ≤ N, M ≤ 5×10⁴, 1 ≤ K ≤ min(N, M), positions ≤ 10⁹. Samples: (N=6, M=3, K=2, A=[1,2,3,7,8,9], B=[1,5,9]) → (6, [1, 9]); (N=5, M=3, K=1, A=[1,8,11,14,14], B=[8,10,12]) → (20, [10]); (N=6, M=2, K=2, A=[1..6], B=[0,100]) → (21, [0, 100]).

## Answer

DP over sites: let dp[k][j] be the minimum cost of serving all houses with A_i ≤ B_j using k facilities, the k-th at B_j. Consecutive chosen sites p < j split the houses between them at their midpoint, so the transition cost is

C(p, j) = Σ_{B_p < A_i ≤ B_j} min(|A_i − B_p|, |A_i − B_j|),

computable in O(log N) from house prefix sums (one binary search for the midpoint split). The answer is min_j dp[K][j] + rightCost(j), where rightCost(j) serves the houses right of B_j. C is Monge, so every DP layer has monotone argmins and costs O(M log N) evaluations by divide & conquer.

Two regimes:

- **Exact layered DP** (K·M ≤ 5×10⁶): run all K layers with parent pointers and backtrack an optimal set.
- **Aliens trick** (larger K·M): F(k), the optimal cost with k facilities, is convex in k (a consequence of the Monge property; also verified numerically below), so a penalised DP g[j] = min_k dp[k][j] + λk plus a binary search on λ finds F(K) = g(λ) − λK for a λ whose optimal-count interval [cmin(λ), cmax(λ)] contains K. The penalised DP is evaluated in O(M log² M) for any λ by merging finalised source blocks into targets with layered divide & conquer (a naive self-referential divide & conquer degrades to Θ(M²) when the argmin stays far left — measured 1.25×10⁹ evaluations at M = 5×10⁴ for huge λ, versus ~3×10⁶ with the block merge). An exact K-set is then recovered from per-state optimal-count intervals: lo[j]/hi[j] (min/max facility count among penalised-optimal prefix solutions ending at j) are computed from the leftmost/rightmost argmins with sliding-window range min/max, and backtracking picks optimal predecessors whose intervals cover the remaining count. The returned set is verified by a direct cost computation before use; should recovery ever fail, the code falls back to the correct value with a resized optimal set (the 80% case).

Verified: all four zip samples through the sample grader (6/[1 9], 20/[10], 21/[0 100]); 400 randomised small instances (N ≤ 10, M ≤ 9, tie-heavy ranges included) where, for every K, both solver paths match brute-force enumeration of all C(M, K) subsets in value and return a set of size K attaining it (3,618 case checks, 0 failures), and F(k) was convex for every K in all 400 instances; a medium cross-check (N=400, M=300, all sampled K) of layered vs Aliens; full-scale runs at N = M = 5×10⁴ on this (heavily throttled) VM: K=500 → 3.7 s, K=2000 → 4.3 s, K=25000 → 5.9 s via Aliens, each returning a verified optimal set, and the K=500 value identical under the forced layered path.

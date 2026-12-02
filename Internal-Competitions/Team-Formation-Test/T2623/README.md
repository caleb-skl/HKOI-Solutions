# T2623 Peacock Aviary

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T2623). C++20 function task; template/grader zip `peacock.zip`.

## Problem

Implement `vector<int> count_peacocks(int N, int K, int Q, vector<int> P, vector<int> C, vector<int> T, vector<int> X, vector<int> Y)`, returning Q+1 counts (before any update, then after each). A rooted tree on nodes 0..N−1 is given by parents P (P[0] = −1, P[i] < i). Each node u has a controller C[u] (0 = Alice, 1 = Bob) and a peacock type T[u] ∈ [0, K). Each day a walk descends from the root, the child at each node chosen by that node's controller. Type τ counts for the day iff Alice has a strategy forcing the walk to visit a τ-node, i.e. with G_τ(u) = [T[u] = τ] OR (C[u] = 0 ? OR over children : AND over children), the count is #{τ : G_τ(root)}. Between days, one point update T[X[i]] := Y[i] is applied.

Constraints of the archived variant (the one in the downloaded zip, whose samples match): N, K, Q ≤ 2×10⁵. Samples: sample 1 (N=5, K=2, Q=1; P=[−1,0,0,1,1], C=[1,0,0,0,0], T=[0,1,0,1,0], update 0→1) → 1, 2; sample 2 (N=K=Q=10) → 6 6 6 6 7 7 8 8 7 6 5.

**Variant note.** The judge page rotates statements for this group. Another variant seen on 2026-11-30 had N, K, Q ≤ 10⁶, a defective example (a C array printed with the out-of-range value 2) and different sample-2 outputs (5 5 6 6 7 7 8 9 8 8 8). The zip variant above is self-consistent and is the one archived.

## Answer

Let F(u) be the set of types forceable from u: F(u) = {T[u]} ∪ (union of the children's F for an Alice node, intersection for a Bob node; just {T[u]} at a leaf). The day's answer is |F(root)|, maintained dynamically under the point updates.

Only "core" nodes — the root, leaves and branching nodes — carry state. A maximal chain of single-child nodes between a core parent p and the core node u below it telescopes (single-child union and intersection both equal the child's set), so that child direction effectively offers Feff(u) = F(u) ∪ S[u], where S[u] is the multiset of types on the chain, kept as a frequency map. For each core node u a sparse hash map stores cnt[u][t] = #{core-children c : t ∈ Feff(c)}, giving O(1) membership tests: t ∈ F(u) iff t = T[u], or (Alice) cnt[u][t] > 0, or (Bob) cnt[u][t] = #core-children of u.

An update changes one node's type a → b, which flips the membership of at most the two types a, b at that node (a chain node instead flips Feff of the core node below it when its chain frequency crosses 0 and the core set does not already supply the type). Flips propagate up the core tree one counter at a time and stop as soon as one is absorbed: the chain above already supplies the type, the parent already has it as its own type, or a counter does not cross its threshold (0 for Alice, degree for Bob). The build inserts every node's type once with the same machinery — all flips are off → on — costing O(N + Σ_{core u} |F(u)|) hash operations; each update costs O(1) per membership flip it actually causes.

Verified: both zip samples via the sample grader (1, 2 and 6 6 6 6 7 7 8 8 7 6 5), and 1020 randomised differential tests against a straightforward per-day O(N·K) recomputation — small random trees, pure chains, stars, caterpillars, binary trees (all-Alice / all-Bob / mixed) and medium random instances — all matching. Performance measured locally: a 2×10⁵ chain with distinct types and 2×10⁵ random updates takes ≈ 0.5 s; a balanced binary tree at the same size ≈ 0.9 s.

**Limit (honest).** The cost is governed by Σ|F(u)|: on adversarial shapes where Θ(N) branching ancestors each accumulate Θ(N) forceable types — e.g. an all-Alice caterpillar with all types distinct — the build is Θ(N²) (N = 2×10⁴ already takes ≈ 94 s locally) and the counters take Θ(N²) memory, so such worst cases are out of reach of this implementation; an update can likewise cost O(N) flips there. Balanced trees (Σ|F(u)| = O(N log N)) and chains (compressed to O(N) total) are fast.

---
*Statement summarised from the task page. HKOI task statement licensed under CC BY-SA 4.0.*

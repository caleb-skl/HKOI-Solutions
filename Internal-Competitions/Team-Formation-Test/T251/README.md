# T251 Moving Marvellous Marbles

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T251). C++20 function task; template/grader zip `marbles.zip`.

## Problem

Implement `long long redistribute(int N, int K, vector<int> A, vector<int> B, vector<int> U, vector<int> V)`. A tree on N ≤ 5×10⁴ nodes is given by edges (U[i], V[i]). Node i starts with A[i] marbles and must end with B[i] (the totals are equal). Moving one marble across one edge costs 1; you teleport for free when empty-handed, so the minimum cost on the tree alone is the sum over edges of the absolute flow across that edge. If K = 1 you may first add one tunnel edge between any pair of nodes; marbles crossing the tunnel also cost 1 each. Minimise the total cost.

Samples: path of 5 with A = [1,0,0,0,1], B = [0,1,1,0,0]: K = 0 → 3, K = 1 → 2. A 6-node example (see sample 3) → 7.

## Answer

Root the tree at 0 and let w[c] be the subtree surplus Σ(A−B) over child c's subtree. Exactly w[c] marbles must cross edge (parent, c) upward, so the K = 0 cost is Σ|w[c]|.

With a tunnel (u, v) carrying flow f in the u→v direction, the signed flow on every tree edge of the u–v path drops by f, so the saving over the K = 0 cost is Σ_e (|g_e| − |g_e − f|) − |f|, where g_e are the signed path flows in the u→v direction. For fixed f, put ψ_f(g) = |g| − |g−f|, X_f(x) = Σ ψ_f(w_e) over the root→x path, and Y_f(x) the same with ψ_f(−w_e). The path sum for (u, v) telescopes to X_f(u) + Y_f(v) − X_f(l) − Y_f(l) with l = lca(u, v), so one bottom-up pass that keeps subtree maxima of X_f and Y_f — forcing the u-side and v-side into different child subtrees of l — computes M(f) = max over ordered pairs of the path sum in O(N). The best saving at this f is M(f) − f (f ≥ 0 suffices; negative f is the same tunnel traversed the other way).

Between two consecutive distinct values of {|w_e|}, every ψ_f(g_e) is linear in f, so M(f) − f is a maximum of linear functions — convex on each such interval, hence maximised at an endpoint. It is therefore enough to evaluate f over the distinct values of |w_e|. Candidates are tried in decreasing order of an O(log N) cap bound (ψ_f(g_e) ≤ max(0, min(f, 2|w_e| − f)) in either direction, and a path has at most diameter-many edges, so M(f) is at most the sum of the diameter-many largest caps), and candidates whose bound cannot beat the best saving found are skipped.

Complexity: O(N · #distinct |w_e|) worst case. The pruning removes most candidates on typical data (balanced tree / random tree / star at N = 5×10⁴ all finish in a few seconds); the adversarial worst case — a path graph with all |w_e| distinct — is about 2.5×10⁹ elementary steps (~17 s single-threaded on the test VM). All arithmetic is 64-bit (subtree sums fit since A, B are int; partial path sums are over disjoint edge sets, so no intermediate exceeds the total base cost in absolute value).

Verified: all three zip samples through the official sample grader (3, 2, 7); 500 randomised tests (N ≤ 12, values up to 10⁶) against a Python brute force enumerating all pairs × candidate f; 150 randomised tests (N ≤ 60, values up to 10⁶) against an independent C++ brute force. All match.

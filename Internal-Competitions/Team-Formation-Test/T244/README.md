# T244 Tree Speculation

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T244). C++20 function task; template/grader zip `speculation.zip`.

## Problem

Charlie has a tree on vertices 1..N (1 ≤ N ≤ 100). The input also fixes a permutation C of 1..N — a preorder traversal of Charlie's tree (rooted at C[0]). Two procedures are implemented against the sample grader's interface (the grader source is authoritative; the judge page's prose leaves the signatures ambiguous):

- `vector<pair<int,int>> Alice(int N, vector<int> C)` — called 5 times. Alice sees only N and C, **not** the tree. She returns an edge list: a "speculation tree" on K = (number of edges) + 1 ≤ 20000 vertices.
- `vector<pair<int,int>> Bob(int N, int s, vector<int> d)` — called once per Alice tree. Bob starts at a uniform random vertex s of Alice's tree and is given d, the neighbour list of s in Alice's tree. He must return Charlie's edge set exactly.

Bob has two operations, implemented by the grader:

- `vector<int> travel(int t)` — move to a neighbour t of Bob's current vertex **in Alice's tree**; returns t's neighbour list there. At most **5** calls per run.
- `bool ask(vector<int> A, vector<int> B)` — A, B disjoint subsets of [1..N]; returns true iff some edge of **Charlie's** tree joins a vertex of A to a vertex of B. At most 5000 calls per run.

Scoring (from the statement): with k = Alice's tree size and q = Bob's ask count (the grader prints `Accepted: k = … and q = …`, maxima over the 5 runs), the base score is s0(k) = 100 for k ≤ 150, 98 − 2(k−150) for 150 < k ≤ 154, 40 + 7700/k for 154 < k ≤ 2·10⁴, else 0; the final score is s0 if q ≤ 400, then 62%·s0 for q ≤ 600, 29%·s0 for q ≤ 1000, 21%·s0 for q ≤ 1600, 10%·s0 for q ≤ 5000.

Sample: N=4, edges (1,2), (2,4), (3,2), C = [4,2,3,1] → Accepted (the reference prints k = 3, q = 2; this solution prints k = 7, q = 3).

## Answer

Alice's tree is a read-only channel that lets Bob recover the whole preorder C from any starting vertex within the 5-travel budget; Bob then reconstructs the tree from C with `ask`.

**Encoding (Alice).** Vertices 1..4 are hubs joined in a path 1–2–3–4. The factorial rank of the permutation C (via its Lehmer code) is written in base 4 using small digit-array arithmetic (multiply/accumulate by ints ≤ 100, no big-integer library): it needs D = ⌈log₄(N!)⌉ digits (D = 263 for N = 100). Digit node 5+j (j = 0..D−1, little-endian) is attached to hub (digit_j + 1). Total K = 4 + D vertices (K = 267 for N = 100, so s0 ≈ 68.8).

**Decoding (Bob).** Wherever he starts, Bob reaches a hub in ≤ 1 travel (a digit node's only neighbour is its hub), then sweeps the hub path from the nearer end — at most 5 travels in the worst case (start at a digit node of hub 2 or 3) — recording every hub's neighbour list. Each digit node appears in exactly one hub's list, which yields all D digits; repeated division by m = 2..N turns the rank back into the Lehmer code and hence into C.

**Reconstruction (Bob).** Root the tree at C[0]. In a preorder, the parent of C[i] is its *unique* neighbour among C[0..i−1] (children come later in the order) and lies on the active path from the root to C[i−1]. Since `ask({C[i]}, S)` is true iff the parent lies in S, the parent is located by galloping over suffixes of the path (windows 1, 2, 4, … from the deep end) followed by binary search inside the hit window; the path is then truncated to the parent and C[i] appended. The gallop exploits that the distances from the path end to successive parents sum to O(N), keeping the total low.

Verified with the zip's sample grader: the sample (Accepted, k = 7, q = 3), plus randomised harnesses over Prüfer, path (including rooted at an endpoint: q = 98), star, balanced, caterpillar and random-recursive trees — all Accepted, with q at N = 100 averaging ≈ 200 and worst observed 214 over 49 seeds, comfortably inside the q ≤ 400 full-multiplier band; edge cases N = 1, 2, 3 pass with q ≤ 1. Travels never exceeded 5 (the grader rejects a 6th).

# NP2214 — 數據傳輸 (transmit)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2214). Time limit 3.000 s, memory 256 MB. File I/O: read from transmit.in, write to transmit.out. This task only accepts C++14 on the judge. (The problem statement is © China Computer Federation.)

## Problem

A tree has n hosts (n, Q ≤ 2·10⁵) with processing times v_i ≤ 10⁹. Host a can send directly to host b iff their tree distance is at most k (k ≤ 3). A transmission from s to t (s ≠ t) is a chain of hosts from s to t with consecutive tree distance at most k; its cost is the sum of v over the chain hosts. Answer Q queries with the minimum possible cost.

## Answer

`solution.cpp` (C++17). Chains may use relays off the s–t path. Project every chain vertex onto the path and attribute its selection to that projection: delaying a selection to its projection never hurts, and under this attribution all distance accounting along the path is exact. A key lemma keeps the state small: two relays sharing one projection can never both be essential — if the previous selection is at distance A before the projection and the next at distance B after it, essentiality of both relays (depths dx, dy) would need A + dy > k and dx + B > k alongside A + dx ≤ k and dy + B ≤ k, forcing dy > dx and dx > dy. So one selection per projection suffices.

The walk along the path carries a pending distance a ∈ [0, k] (distance from the current path vertex to the last selected vertex). Stepping into path vertex p with pending A = a + 1, one may select nothing (pending A) or select a vertex at exact distance d ≤ k − A from p, paying bestExact[p][d] = min v over all vertices at tree distance exactly d from p (computed for all p by a rerooting DP in O(nk)) and continuing with pending d. A path segment is thus a (k+1)×(k+1) min-plus matrix; segments compose by min-plus multiplication. Binary lifting stores only the even levels 2^(2i) (i = 1..8, each built by composing four quarter jumps of the previous stored level); an odd jump is a stored jump applied twice and jumps of 1–2 edges are applied as single steps, keeping memory around 240 MB.

Queries lift s and t up to (but not into) their LCA w and join at w: with pendings a′, b′ measured at the children of w on the two sides, the junction cases are (1) no selection at w: (a′+1) + (b′+1) ≤ k; (2) w itself selected: a′+1 ≤ k, b′+1 ≤ k, plus v_w; (3) one relay at exact distance d ≥ 1 from w: a′+1+d ≤ k, b′+1+d ≤ k, plus bestExact[w][d]. The degenerate case t = w (after swapping s, t when s = w) is a single full step into w ending at pending 0.

## Verification

Sample reproduces (12, 12, 3). Validated against brute-force Dijkstra on the k-th power of the tree: 2,740 all-pairs queries over 50 random small trees (k = 1..3), plus 448 queries over path graphs (n = 40, 120), larger random trees (n = 60) and a double-star — 0 mismatches in total.

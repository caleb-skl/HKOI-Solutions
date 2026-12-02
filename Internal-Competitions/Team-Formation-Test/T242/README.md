# T242 Perfect Tour

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T242). C++20 function task; template/grader zip `tour.zip`. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Implement `bool perfect_tour(int N, int M, int K, vector<int> X, vector<int> Y)`. On an N×M grid (N, M odd, 3 ≤ N, M < 10⁵), the cells with both coordinates odd are pillars. A frog jumps between pillars at offset (±2, 0), (0, ±2) or (±2, ±2); a jump collects the coin (if any) on the midpoint cell. K ≤ 10⁵ coins sit on distinct non-pillar cells. A Perfect Tour is a closed sequence of exactly K jumps that collects exactly one new coin per jump (hence every coin exactly once) and returns to its starting pillar. If one exists, call `report(U, V)` once with the K+1 visited pillars and return true; otherwise return false.

Samples: (3,3) with coins (1,2),(2,1),(2,3),(3,2) → Yes, e.g. (1,1)→(1,3)→(3,3)→(3,1)→(1,1); adding the centre coin (2,2) → No; (3,9) with coins (1,2),(2,2),(1,4),(2,4),(1,6),(2,6),(1,8),(2,8) → Yes; (5,3) with coins (1,2),(2,1),(2,2),(4,2),(4,3),(5,2) → No.

## Answer

Work in pillar-lattice coordinates: pillar (r, c) is the cell (2r+1, 2c+1). Every coin is the midpoint of a jump segment: a coin with exactly one even coordinate lies on a unique horizontal/vertical pillar edge, while a coin with both coordinates even is the centre of a 2×2 pillar block and lies on **either** of the block's two diagonals. A Perfect Tour is exactly an Eulerian circuit of the pillar graph whose edges are the coin segments — every coin used once, consecutive jumps sharing a pillar, closed. So a tour exists iff diagonals can be assigned to the (even, even) coins so that (a) every pillar has even degree and (b) all edges lie in one connected component (isolated pillars ignored); the circuit is then extracted with Hierholzer's algorithm.

The parity condition is the crux. Fix every diagonal coin to the block's main diagonal (top-left ↔ bottom-right) and let rhs[p] be the parity (fixed-edge degree + main-diagonal degree) at pillar p. Flipping one block's diagonal toggles the parity of all four corners, so with flip variables f_b ∈ {0,1} we need Σ_{b ∋ p} f_b = rhs[p] for every pillar p — the block/pillar incidence system of the grid. Ordering blocks and pillars in raster order makes this system triangular: the unique candidate is

f*(block (r, c)) = XOR of rhs over the rectangle [0..r] × [0..c],

which satisfies all interior equations identically; the last pillar row and column give the consistency conditions that every row and every column of rhs has even parity (otherwise the answer is No). The candidate is feasible iff f* = 0 on every block without a diagonal coin. Checking that without materialising the grid (up to ~2.5×10⁹ blocks): the total area of {f* = 1} is computed by a sweep over pillar rows, where the column profile of f* is a suffix-toggle parity function maintained as a transition set in a treap augmented with the alternating sum Σ (−1)^{i+1} (L − t_i) = width where the parity is 1; f* on the coin blocks themselves is evaluated by an offline Fenwick (xor) sweep. Feasibility ⟺ area equals the number of coin blocks with f* = 1. Total complexity O(K log K), sparse in the coins only.

Verified: all four zip samples (Yes / No / Yes / No; the Yes tours are valid circuits — sample 3's circuit differs from the printed one, which is also valid). Randomised validation against two independent brute forces — an exhaustive DFS over frog walks (no Eulerian assumption) and an enumeration of all diagonal assignments — on 3,000 small instances (N, M ≤ 7, K ≤ 8) and ~2,000 further instances including random closed trails (guaranteed-Yes) and grids up to 13×13 with up to 12 diagonal coins: all verdicts agree and every reported tour was checked jump by jump. A random 10⁵-coin instance on a 99999×99999 grid and a 99,998-coin rectangular cycle both finish in under 0.2 s.

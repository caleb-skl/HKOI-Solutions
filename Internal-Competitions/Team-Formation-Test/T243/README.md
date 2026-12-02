# T243 Round Table Knights

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T243). C++20 function task; template/grader zip `knights.zip`. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Implement `void init(int N, vector<int> S, vector<int> V)` (called once) and `long long query(int T)` (called up to 2×10⁵ times).

There are M = 2^N − 1 knights (2 ≤ N ≤ 17) in a circle, with strengths S[0..M−1] in clockwise order; you, the guest, are inserted into one of the M gaps, uniformly at random. The tournament lasts N rounds. Each round you choose to fight the knight on your left or on your right; the stronger fighter wins and absorbs the loser's strength (strengths add). Meanwhile the remaining knights are paired up in exactly one way (below) and fight the same way. Winning k rounds pays V[k] (V[0] = 0 < V[1] < … < V[N] ≤ 10⁵). You play to maximise the rounds won. `query(T)` returns M × (expected prize) for a guest of strength T (0 ≤ T ≤ 10⁹) under optimal play — always an integer.

**Pairing rule** (the statement defines it only through figures; this is the rule as cross-checked against the worked example and both sample tests): once you and your chosen opponent are removed, the remaining knights form a path along the circle, and they are paired in the unique perfect matching by adjacent pairs — consecutive pairs (1st, 2nd), (3rd, 4th), … along the path (the same pairing counted from either end). Winners keep their circular order. You win your fight iff your strength is **strictly greater** than your opponent's (a tie is not a win: in the worked example, strength 50 cannot beat the neighbouring 50).

Worked example: N=3, S=[10,20,30,40,50,6,100], V=[0,1,10,100]. query(40) = 24: the rounds won from the 7 gaps are 1,1,2,2,0,1,1, and 1+1+10+10+0+1+1 = 24. query(888) = 700 = 7 × 100. Sample 2: N=4, S=[3,1,4,1,5,9,2,6,5,3,5,8,9,7,0], V=[0,2,3,5,10], T = 8,6,0,4,7 → 88, 49, 0, 23, 81.

## Answer

After t rounds you have absorbed a contiguous arc of exactly 2^t − 1 knights, and the remaining knights are partitioned into consecutive blocks of size 2^t tiling the complementary arc, aligned to its ends (induction: the blocks pair consecutively each round, and you always absorb one whole end block). So a game state is just an interval of length 2^t − 1 on the tripled circle: your two neighbours are the two end blocks of the complementary arc, their sums come from prefix sums, and your absorbed sum is the interval sum.

Define need_k(L, t) = the minimum initial T that wins k more rounds from the interval starting at L of length 2^t − 1. Winning one fight against a block of sum b when you have already absorbed a requires T ≥ b − a + 1, so

need_k(L, t) = min over the two neighbour blocks of max(block − absorbed + 1, need_{k−1}(expanded interval)),

with need_0 = −∞ and need_k = +∞ when fewer than k rounds remain. The DP runs level by level from t = N down to 0 in O(M·N²) time. At t = 0 it gives a threshold τ[g][k] for every gap g and every k; sorting each column and using Σ_g V[rounds_g(T)] = Σ_k (V[k] − V[k−1]) · #{g : τ[g][k] ≤ T} answers each query with N binary searches.

Verified: both zip samples through the sample grader (24, 700 and 88, 49, 0, 23, 81); an independent brute-force game-tree simulator (explicit circle, all your choices) agrees with an independent top-down interval DP on 571,692 per-gap checks (400 random instances, N = 2..6, every gap, every T in 0..60, strengths including 0s and duplicates), and the filed solution's aggregate answers agree with the brute force on 10,000 further random queries. Max-size stress (N = 17, Q = 2×10⁵) runs in about 1.1 s including input parsing.

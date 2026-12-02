# T253 Peaceful Pirate Pairs

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T253). C++20 function task; template/grader zip `pirate.zip`.

## Problem

Implement `vector<bool> solve(int N, int K, vector<int> A, vector<int> B, int M, vector<int> X, vector<int> Y, int Q, vector<int> T, vector<int> C)`. On an N×N grid there are K island cells (A[i], B[i]) and M pirate ships at (X[i], Y[i]), none on an island. Two ships conflict iff they are in the same row with no island of that row strictly between them and no barrier column strictly between them. Barriers are column-wide and initially absent. There are Q updates: type 1 places a barrier on column C[i] (guaranteed to hold no ship and no barrier), type 2 removes the barrier on column C[i]. Removing a barrier never removes an island in that column. After each update, report whether the ocean is peaceful (no conflicting pair).

Constraints of the archived variant (the one in the downloaded zip, whose samples match): 2 ≤ N ≤ 2×10⁵, 0 ≤ K, M, Q ≤ 2×10⁵. Samples: (N=4, no islands, ships (1,3),(1,0); add barrier 2, remove barrier 2) → Yes, No; the 9×9 sample → No, No, Yes, Yes, Yes, No; (N=5, island (0,1), ships (0,0),(0,2),(0,4); add 1, add 3, remove 1) → No, Yes, Yes.

**Variant note.** The judge page rotates statements for this group. An earlier variant seen on 2026-11-30 has the same core problem with N ≤ 10⁹, K+M+Q ≤ 6×10⁵, a 1.5 s limit and slightly different subtasks; the algorithm below is coordinate-sparse and solves that variant too. One caution: that variant's printed Example 1, as transcribed, claims the first answer is "No" after placing a barrier on column 2 between the only two ships — this contradicts its own Sample Test 1 (identical situation, answer "Yes") and the rules as stated, so it appears to be a transcription/page error; the semantics archived here are the ones matching all three zip samples and the other variant's examples.

## Answer

Only consecutive ships within one row-segment matter: in each row, islands split the sorted ship columns into groups, and a conflict exists iff some two ships consecutive inside a group conflict (if a farther pair in the group has no island and no barrier between them, neither does the consecutive pair at its left end, whose interval is a subset). This gives at most M static candidate pairs (a, b), a < b. A pair is an active conflict iff no barrier column lies strictly between a and b.

Maintain the number of uncovered pairs under barrier insertions/deletions. When a barrier c is inserted with current neighbours L < c < R in the barrier set, the pairs it newly covers are exactly those with L ≤ a < c < b ≤ R: a pair with a < L or b > R was already covered by L or R, and any pair with a in [L, c) and b in (c, R] had no barrier strictly inside before. Removal of c is symmetric: the pairs that become uncovered are the same rectangle count against the neighbours L, R that remain.

Counting static points (a, b) in such rectangles is done with a persistent segment tree: sort the pairs by a, build one version per prefix (over compressed b), and answer each rectangle as a difference of two prefix queries. Each update costs O(log M) for the rectangle count plus O(log Q) for the barrier set; preprocessing is O(M log M). Everything is coordinate-based (hash maps group islands/ships by row), so N up to 10⁹ costs nothing extra.

Verified: all three zip samples through the sample grader, the other variant's examples 2 and 3 (recomputed), 600 randomised brute-force tests (N ≤ 8, conflicts recomputed from scratch after every update), and a max-size sparse stress (M = Q = 2×10⁵, N = 10⁹) running in about 0.5 s.

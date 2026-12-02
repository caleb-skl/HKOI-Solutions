# T2612 Mini Metro II

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T2612). C++20 function task; template/grader zip `metro.zip`.

## Problem

Implement `long long minimum_cost(int N, vector<int> T, vector<int> S)`. A circular metro line has stations 0..N−1 in clockwise order. Each station is classified triangular or square; station 0 must be triangular and station N−1 must be square, the rest are free. Passengers at station i who want a triangular (resp. square) station ride clockwise to the first station of that type (staying put if station i already has that type); T[i] and S[i] are the two passenger counts. Minimise the total travel time (passengers × stations travelled, summed).

Constraints of the archived variant (the one in the downloaded zip, whose samples match): 2 ≤ N ≤ 5×10⁵, 0 ≤ T[i], S[i] ≤ 10⁶. Samples: (N=3, T=[3,6,5], S=[6,7,3]) → 23; (N=6, T=[3,1,4,1,5,9], S=[2,6,5,3,5,8]) → 23.

**Variant note.** The judge page rotates statements for this group. An earlier variant seen on 2026-11-30 had N ≤ 10⁶, T[i], S[i] ≤ 10⁹ and printed sample 1 as 12 — that value is inconsistent with the stated rules (the claimed optimal classification costs 23 by direct computation; 12 is only a partial sum), so that variant's example appears defective. The zip variant above is self-consistent and is the one archived; the algorithm below solves both (with 64-bit care: the loose variant's worst-case total could exceed int64, the zip variant's cannot).

## Answer

Station types form alternating blocks around the circle. Inside a block of type τ, passengers wanting τ pay 0; passengers wanting the other type ride to the first station of the next block, so a block (l..r) of type τ costs Σ_{i=l}^{r} W_{1−τ}[i]·(r+1−i), where W₀ = T, W₁ = S — independent of the neighbouring blocks' lengths. The circle breaks at station 0 (its block is triangular and does not wrap, since station N−1 is square); the last block's exit wraps to station 0, i.e. position N.

So: partition [0, N−1] into alternating blocks, first triangular, last square, minimising the sum of block costs. With prefix sums of W and of W[i]·i, a block cost is O(1), and the DP transition for a block of type τ ending at r starting at l is

DP = (r+1)·PW[r+1] − PWi[r+1] + min over l of [ (DPprev[l−1] + PWi[l]) − (r+1)·PW[l] ],

a minimum of lines (slope −PW[l], non-increasing as l grows) queried at increasing x = r+1 — a monotone convex hull trick with __int128 cross-multiplication. Total O(N) time and memory.

Verified: both zip samples (23, 23) and 3000 randomised brute-force tests (N ≤ 10, all 2^(N−2) classifications enumerated).

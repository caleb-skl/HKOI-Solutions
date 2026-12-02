# T241 Introvert Seating

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T241). C++20 function task; template/grader zip `seating.zip`. Time limit 1.5 s, memory 1024 MB.

## Problem

Implement `std::variant<bool, std::vector<int>> recover_plan(int N, int X, int Y)`. N people enter one by one and sit on seats 0..N−1 in a line. Person 0 chooses any seat; every later person chooses a seat maximising the distance to the nearest occupied seat (any maximiser is allowed). It is known that person X (0-based) sits at seat Y. Return the lexicographically smallest seating order (entry i = seat of person i) consistent with that, or `false` if none exists. 1 ≤ N ≤ 5×10⁵, 0 ≤ X, Y < N.

Samples: (5, 0, 1) → `1 4 0 2 3`; (5, 1, 1) → Impossible (person 1 must take a corner seat).

## Answer

Call the distance of a seat to the nearest earlier seat its **label**. Labels are taken in non-increasing order: all seats with label > σ are seated before any seat with label σ, and so on. The occupied seats split the row into independent gaps — two end gaps and interior gaps between consecutive occupied seats — and the multiset of labels a gap produces depends only on its length:

- interior gap of L empty seats: the first seat placed in it has label ⌊(L+1)/2⌋ (the midpoint; two choices when L is even) and splits it into gaps of lengths ⌊(L−1)/2⌋ and ⌈(L−1)/2⌉;
- end gap of L seats: its corner is placed first with label L, leaving an interior gap of length L−1.

Inside one gap, a seat s with label σ is preceded by its σ-labelled ancestors in the gap's splitting tree and followed by its σ-labelled descendants; every other σ-seat can be interleaved freely, so the number of σ-seats before s ranges over a full interval. Checking all gaps of diameter < 120 shows that for σ ≥ 2 there are never σ-ancestors or σ-descendants (labels strictly decrease down the tree), and for σ = 1 the pair (ancestors A, descendants D) is one of (0,0), (0,1), (1,0): A = 1 only when s splits a diameter-2 gap whose parent gap has diameter 3, D = 1 only when s splits a diameter-3 gap.

Hence, with G(σ) / Tot(σ) the global numbers of still-unseated seats with label > σ / = σ, seat Y can still be seated exactly at time X iff for some label σ achievable by Y in its current gap,

G(σ) + A ≤ X − (seats already placed) ≤ G(σ) + Tot(σ) − 1 − D.

The achievable labels of Y are enumerated by walking the midpoint choices of its gap (memoised on the gap endpoints); the σ = 1 ancestor/descendant pairs come from the same walk. The solver places seats greedily: at each step before X it tries the current argmax seats in increasing order (step 0: all seats), keeping the first one that passes the interval test, with all gap/label bookkeeping maintained incrementally (gaps in an ordered set keyed by score, label counts in a Fenwick tree). At step X it seats Y — the test guarantees Y is an argmax seat by then — and afterwards it fills the row greedily with the smallest argmax seat, which needs no further checks.

Verified: both zip samples through the sample grader; exhaustive comparison against a brute-force enumerator for **all** (X, Y) with N ≤ 9 (exact lexicographically smallest plan or Impossible in every case); cross-checked against an independent Python implementation of the same characterisation on 98 random cases with N = 10..16; 300 random validity checks for N = 10..60. Measured on this (throttled) VM: N = 5×10⁵, X = 0 in ≈ 0.8 s; N = 10⁵, X = 99999 in ≈ 0.5 s; the slowest shape found is X = 1 at N = 10⁵ (step 0 scans ≈ N/2 first-seat candidates), ≈ 1.3 s against the 1.5 s limit.

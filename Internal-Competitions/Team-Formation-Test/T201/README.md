# T201 Font Size

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T201). Standard stdin/stdout task with a special judge (any satisfying assignment is accepted). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Assign each of N positions a value in [1, T] (N, M, T ≤ 10^5) subject to M constraints (L_i, R_i, S_i): if S_i > 0 every position in [L_i, R_i] must equal S_i; if S_i = 0 the interval must not be constant. Output any satisfying assignment ("YES" plus the values) or "NO". (The page's constraint line writes "i = 1…N" where M is meant — a typo on the page.)

## Answer

Positive constraints are painted with a DSU next-unpainted-position sweep; a position forced to two different values is an immediate "NO", as is a length-1 zero interval, or any zero interval when T = 1.

A zero interval fails iff every position in it ends up equal. For T ≥ 3: such an interval is unsatisfiable iff it is entirely forced to a single value (checked directly). Otherwise place a "break" at every adjacency that is not forced-equal — maximal break-free segments then each contain at most one forced value, and colouring the segments in order (a free segment also avoids the next segment's forced value, possible since T ≥ 3) makes every non-fully-forced zero interval contain a break.

For T = 2 an exact DP is used instead: scanning positions, the state is the current bit plus the best (largest) last-break position — for equal bits a later last break dominates, since an open interval [L, R] is already satisfied iff the last break is ≥ L; arriving at position i requires last break ≥ max{L : zero interval [L, i]}. Parent pointers reconstruct the assignment.

Validation: both official samples are answered correctly (sample 1 with a different valid assignment), and 1,500 randomised small cases (N ≤ 7, T ∈ {1, 2, 3}) match brute force — verdicts and assignments all check. Nothing was submitted to the judge; solutions are written and tested locally only.

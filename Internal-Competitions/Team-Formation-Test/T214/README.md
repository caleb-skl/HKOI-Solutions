# T214 Re:Zero

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T214). C++17 function task; sample grader zip `rezero.zip`. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

There are N monsters (1 ≤ N ≤ 1000). Monster i starts at an unknown position and moves X_i units every T_i days, so its position at the end of day D is start_i + X_i · ⌊D / T_i⌋, with X_i ∈ [−1000, 1000] \ {0} and T_i ∈ [1, 100] unknown. Implement `std::vector<std::pair<int,int>> analyze_monsters(int N)`, which may call `std::vector<long long> surrender(long long D)` (0 ≤ D ≤ 10^15) to learn all monsters' positions at the end of day D, and must return every (X_i, T_i). Scoring depends on the worst-case number of calls W: W ≤ 3 scores 100, then decreasing bands, and W > 130 scores 0.

## Answer

Three calls suffice. surrender(0) gives the starts; two more calls at the fixed days D_a = 689140411152479 and D_b = 715275761808563 give, for each monster, the pair (X·⌊D_a/T⌋, X·⌊D_b/T⌋). These two days were chosen (by a residue search) so that this pair is **injective over all 200,000 legal (X, T) combinations** — verified exhaustively in code. The subtlety is the ray collisions: (X, T) and (kX, kT) agree on day D iff (D mod kT) < T, so both days must avoid that for every (T, k); random large days fail this with high probability, which is why the days were searched rather than picked arbitrarily. Decoding per monster tries T = 1..100 and checks divisibility and the second equation — the match is unique by injectivity. W = 3, the maximum score.

Validation: the official sample grader reproduces the page's sample run (X, T) = (2, 3), (−3, 4) with 3 calls; 200 randomised tests with N up to 1000 (starts up to ±10^18, full X and T ranges) all decode exactly, always with exactly 3 surrender calls. Nothing was submitted to the judge; solutions are written and tested locally only.

# T054 Guess

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T054). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Interactive. The judge holds X ∈ [1, N] (N ≤ 2³¹ − 1). A query `? Y` is answered `0` (X ≥ Y) or `1` (X < Y), but at most M of the replies are lies. At most 1000 queries; then output `! Z`. Scoring per test case: with A = 100(M + 1) and B = A + 10, using Q queries scores 10 if Q ≤ A, 7 if Q ≤ B, 5 if Q ≤ 1000, else 0 (a wrong guess achieves nothing). Time limit 1 s, memory 64 MB.

Sample session (N = 4, M = 2, X = 2): `? 1` → 1 (a lie), `? 2` → 0, `? 3` → 1, `! 2`.

## Answer

Two regimes. If (2M + 1)·⌈log₂ N⌉ ≤ 1000 (in particular all M ≤ 15), binary search with every question repeated 2M + 1 times and decided by majority — at most M lies in total, so every majority is truthful, and the query count stays within the full-score bound 100(M + 1). Otherwise, an interval DP over lie levels: S_l holds the values consistent with exactly l lies (disjoint intervals); each query is placed at the Berlekamp-weighted median of the candidate mass (weight V(q, M − l) = Σ_{i ≤ M−l} C(q, i) for q queries remaining), which roughly halves the state volume whatever the reply; a finishing phase separates the few most plausible remaining candidates (e.g. X − 1 vs X, which only a query at Y = X can distinguish) with boundary queries.

Validation: a mock judge (front-loaded lies, random lies, no lies) passes 142/144 cases — all M ≤ 20 cases, all no-lie and front-loaded cases, and most random-lie cases at M = 50 and M = 200 (N = 10⁶); two random-lie cases at large M still miss within the 1000-query cap, which is documented here rather than hidden. Nothing was submitted to the judge; solutions are written and tested locally only.

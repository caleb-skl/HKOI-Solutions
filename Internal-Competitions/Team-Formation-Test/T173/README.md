# T173 Secret Meeting

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T173). Standard stdin/stdout task. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Person i stands at (x_i + t·u_i, y_i + t·v_i) on day t (all of x_i, y_i, u_i, v_i are even). The travel cost from (x_1, y_1) to (x_2, y_2) under the metro pricing constants (C, D) is max(C·|x_1 − x_2|, D·|y_1 − y_2|) — the ordinary cost C·|Δx| + D·|Δy| with the cheaper of the two legs free (the "Nonapus card"). The input gives N, T, the persons, and then Q independent guesses (C_i, D_i). For each guess, choose a day t ∈ [1, T] and an integer meeting point (X, Y) minimising the maximum travel cost over all members; output the earliest day achieving the minimum, and the minimum cost.

Constraints (live-last subtask variant): N ≤ 4·10^4, T ≤ 5·10^5, |x_i|, |y_i| ≤ 10^9, |u_i|, |v_i| ≤ 2000, Q ≤ 10^5, 1 ≤ C_i, D_i ≤ 10^9. (The page also rotates an older subtask table with an undefined symbol M and convex-polygon cases; the statement text itself is the one above in every observed load.)

Research note: the first research pass on this task reported a different cost function ("Manhattan distance divided by 2") and a different input format; both were wrong. The statement above is from a screenshot-verified verbatim re-read, and it reproduces all samples exactly (below).

## Answer

For a fixed day t, the minimax problem separates over the coordinates: since max_i max(A_i, B_i) = max(max_i A_i, max_i B_i) and X, Y are chosen independently,

min over (X, Y) of the maximum cost = max( C · rangeX(t) / 2, D · rangeY(t) / 2 ),

where rangeX(t) = max_i (x_i + t·u_i) − min_i (x_i + t·u_i) is the horizontal spread of the positions (the best X is the midpoint; all positions are even, so the ranges are even and the halving is exact), and rangeY(t) likewise.

Each range is a convex piecewise-linear function of t (a max of lines minus a min of lines). Because the slopes u_i, v_i are bounded integers (|slope| ≤ 2000), each envelope has at most 4001 distinct slopes; the solution tabulates rangeX and rangeY for all t ∈ [1, T] by walking the envelopes' breakpoints (exact fraction comparisons with __int128). Per query, g(t) = max(C·rangeX(t), D·rangeY(t)) is discrete-convex in t, so a binary search on the sign of g(t+1) − g(t) finds the leftmost minimiser — the earliest optimal day. Total complexity O(N + T + Q log T); a maximal random instance (N = 4·10^4, T = 5·10^5, Q = 10^5) runs in ~0.2 s.

Validation: both samples reproduce exactly (day/cost pairs 1 4, 3 15, 2 14 for the three queries of sample 1 — e.g. query (10, 3) on day 3 at (8, 3): costs 3, 15, 15 — and 1 1 for sample 2), and the solution matches a direct brute force over days and meeting points on 300 randomised small cases. Nothing was submitted to the judge; solutions are written and tested locally only.

# T222 Wormhole

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T222). C++17 function task; template/grader zip `wormhole.zip`. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A strip of N cells (2 ≤ N ≤ 10^18) can be folded in half repeatedly — a fold is possible only while the current length is even, and folds all layers together; each fold is U (the moving half lands above the stationary half) or D (below). After folding, travel is possible only inside a vertical column, and the cost between two cells in a column is their distance in the stack. Implement `void init(int64 N)` and `pair<int64, string> wormhole(int64 A, int64 B)` for Q ≤ 10^5 independent queries: return the minimum possible distance K and a fold sequence attaining it (100% scoring; a merely valid sequence with the correct K scores 80%), or (−1, "Impossible") if A and B can never share a column; "Nil" for the empty sequence.

Samples: N=4 with queries (1,1), (0,3), (0,2), (0,1) → `0 Nil`, `1 U`, `2 UD`, `1 UD` (the statement also accepts `2 UU` and, by the achieving rule, `1 DU`); N=3, query (0,2) → `-1 Impossible`.

## Answer

At most t = v₂(N) folds are possible. Positions do not depend on directions: with L = N/2^{i−1}, fold i sends p → p if p < L/2 (stationary) and p → L−1−p otherwise (moving). The layer of a cell after k folds is a k-bit number whose bit i−1 is γ_i XOR (moving_{i+1} ⊕ … ⊕ moving_k), where γ_i = [dir_i = U] for a moving fold and [dir_i = D] for a stationary one (a later moving fold complements all earlier bits, a later stationary fold leaves them). Writing δ_i for the XOR of (moving_j(A) ⊕ moving_j(B)) over j < i, the two layers of A and B can differ exactly at positions D(k) = {i ≤ k : δ_i ≠ δ_{k+1}}, each contributing an independently signed ±2^{i−1} (the sign is chosen by dir_i); all other positions agree whatever the directions. Hence the minimum distance for this k is 2^h − Σ_{i ∈ D(k)} 2^{i−1} with h = max D(k) (0 if D(k) is empty), attained by signing the top term + and the rest −. Minimise over all k ≤ t with p_k(A) = p_k(B), preferring the shortest sequence on ties, and read the directions off the required signs. Each query costs O(t) ≤ 60 steps.

Validation: all official samples reproduce the required K values; an exhaustive check over **every N from 2 to 130 and every pair (A, B)** (740,804 pairs) against a brute force over all fold sequences confirms the minimum distance, the impossibility verdicts, and that every returned sequence attains its K under simulation. Nothing was submitted to the judge; solutions are written and tested locally only.

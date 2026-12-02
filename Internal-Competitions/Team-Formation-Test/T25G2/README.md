# T25G2 Sliding Crates

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T25G2). Standard stdin/stdout task; the statement was identical on all page loads (no variant rotation observed for this task).

## Problem

A canyon has N columns with depths D[1..N]. M crates are dropped one at a time and removed before the next drops, so each is independent. A crate of width W dropped at position X (its leftmost column) lands at height h = min(D[X..X+W−1]). It then repeatedly slides one step right whenever the new window minimum h′ = min(D[X+1..X+W]) satisfies h′ > h (with h := h′), and stops when h′ ≤ h or it reaches the right edge. Output each crate's final position.

Constraints: 1 ≤ N, M ≤ 10⁵; 1 ≤ D[i] ≤ 10⁹; 1 ≤ W ≤ N; 1 ≤ X ≤ N−W+1. Samples: D = [1,3,2,3,3,2], crates (4,2), (1,1), (2,5), (1,3) → 2, 2, 5, 4. D = [2,3,5,4,1], crates (1,1), (2,2), (3,2), (2,4) → 3, 3, 2, 4.

## Answer

Write m_p = min(D[p..p+W−1]) for the window minimum at position p. The two consecutive windows share W−1 cells; writing s = min(D[p+1..p+W−1]), we have m_p = min(D[p], s) and m_{p+1} = min(s, D[p+W]). Hence m_{p+1} > m_p holds exactly when D[p] < s and D[p+W] > D[p], i.e.

> the crate slides from p ⟺ D[p] < min(D[p+1..p+W]).

Let L[p] be the first index after p with D[L[p]] ≤ D[p] (the next less-or-equal element), and d[p] = L[p] − p (∞ if none). The slide condition is exactly d[p] > W, independent of everything else about the crate. So a crate (W, X) stops at the **first** position p ≥ X with d[p] ≤ W — or at the last legal position N−W+1 if no such p exists in range (it can never move past there anyway).

Compute all L[p] in O(N) with a monotone stack scanning right to left (pop while the stack top's depth is strictly greater than D[p]; the remaining top is L[p]). Build a segment tree over d[1..N]; each crate is answered by a range-minimum check plus a walk to the first position with d[p] ≤ W, in O(log N). Total O((N + M) log N) time, O(N) memory. No per-crate simulation: the strictly increasing-depth worst case, where a naive simulation slides Θ(N) steps per crate (Θ(N·M) overall), is answered by the same O(log N) walk since every d[p] = ∞ there.

Verified: both samples; 22,624 crate cases from 3,000 randomised small tests (N ≤ 14, with tiny depth ranges to force ties) against a direct step-by-step simulation of the statement; stress tests at N = M = 10⁵ with increasing, decreasing and random depths (all three together under 0.6 s), including the exact invariants that increasing depths send every crate to N−W+1 and decreasing depths leave every crate at X.

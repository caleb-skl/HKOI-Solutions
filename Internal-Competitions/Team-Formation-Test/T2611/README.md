# T2611 Gem Collection

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T2611). C++20 function task; template/grader zip `gem.zip`.

## Problem

There are N types of gems, N gems of each type, N² gems in total indexed 0..N²−1 with a hidden type array A (3 ≤ N ≤ 100). Implement `void identify_gems(int N, int T)` (T is the subtask number; called at most 5 times per run with A fixed per call) using two library functions:

- `int measure(vector<int> I)`: I must contain exactly N distinct indices; returns the number of unordered pairs in I whose gems share a type. At most 128000 calls per `identify_gems` call.
- `void report(vector<int> I)`: must be called exactly N times, once per type, each call listing exactly the gems of one type.

Scoring: subtasks 1–3 give full marks when correct; subtask 4 (46 pts) gives 46 / 34 / 18 points for total measure calls Q ≤ 27000 / ≤ 32000 / otherwise; subtask 5 (24 pts) gives 24 if Q ≤ 27000, else 24·27000/Q. Subtask notes: 1 (7 pts) N ≤ 40 and A[i] = i for i < N; 2 (8) N ≤ 40 and A[i] = 0 for i < N; 3 (15) N ≤ 40; 4 (46) A[i] = 0 for i < N; 5 (24) no restriction. (These constraints are as transcribed from the judge page; the page is known to rotate variants in this group — see the T2612 README — but T2611 showed the same statement in both sessions on 2026-11-30.)

Sample: N=3, A=[0,0,2,1,1,0,2,1,2] → grader prints `Correct: Q = 3` for the template's worked example.

## Answer

All intermediate sets are unions of whole types, so nothing ever mixes types.

- **Bootstrap.** Fix a core C of N−1 gems. For every other gem x, measure(C ∪ {x}) = pairs(C) + #{c ∈ C of x's type}; the minimum-value class is exactly the set of gems whose type does not occur in C (at least one type is missing, |C| = N−1). Pair-tests inside that class, padded with N−2 core gems (their types are absent from the class, so each value is a constant plus the match indicator), extract the first pure group P.
- **Exact primitives once P is known.** Padding with N−2 gems of P makes pair-tests exact: measure({a, b} + pad) = C(N−2, 2) + [type(a) = type(b)]. And pairs(C) of any core is a single query: pad C with a P gem, which matches no core gem.
- **Recursive splitting.** A scan of a pool with a uniformly random (N−1)-subset core partitions the rest by match count (random cores are essential: with positional cores, sorted or perfectly interleaved layouts give every type the same count and the scan splits nothing). Core gems are attached to their class by probing a few class gems with exact pair-tests; unattached gems become strays. Pools of at most 5 types are finished by direct pair-test extraction.
- **Assembly.** Each stray is placed by binary search over the partial clusters: a query whose core holds the representatives of half the candidates (filled with P gems, which match nothing) tells whether the stray's type is in that half — about log2(#clusters) queries per stray, verified by one pair-test. Remaining partial clusters of one type are merged by rep tests.

Query count measured locally: worst ≈ 7.7×10⁴ over 1000 random tests (N up to 100) and ≈ 8.9×10⁴ on structured layouts (prefix patterns of subtasks 1/2/4, sorted blocks, interleaved types) — always correct and under the 128000 cap, but above the 27000 full-score line for subtasks 4–5 at large N, so those subtasks earn partial credit (subtask 4's lowest tier, subtask 5 scaled). Subtasks 1–3 (N ≤ 40, Q ≈ 1.3×10⁴) are unaffected.

Verified: sample grader (`Correct: Q = 14` with this solution), 1000 randomised grader tests, and structured-layout tests, all correct.

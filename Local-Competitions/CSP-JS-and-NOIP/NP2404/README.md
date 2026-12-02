# NP2404 — 接龍 (chain)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2404). Time limit 2.000 s, memory 512 MB. File I/O: read from chain.in, write to chain.out. (The problem statement is © China Computer Federation.)

## Problem

n people each own an integer sequence S_i (Σ|S_i| ≤ 2×10⁵ per dataset, values ≤ 2×10⁵). A game has several rounds; in each round a person p — different from the previous round's person — picks a contiguous subsequence of S_p of length in [2, k] as that round's chain. The first round's chain must start with the value 1; every later round's chain must start with the previous round's last element. For q ≤ 10⁵ queries (r_j, c_j), r_j ≤ 100, decide whether a game of exactly r_j rounds exists whose last round ends with c_j; output 1 or 0.

Sample: S = [1 2 3 4 1], [1 2 5], [5 1 6], k = 3; queries (1,2), (1,4), (2,4), (3,4), (6,6), (1,1), (7,7) → 1, 0, 1, 0, 1, 0, 0.

## Answer

`solution.cpp` (C++17). Let A_t(v) be the set of possible last-round persons over all t-round games ending at value v, stored capped as NONE / {p} / MANY (≥ 2 distinct). The cap is a sufficient statistic: person p′ can play round t+1 from v iff A_t(v) is not NONE and not exactly {p′} — the exact set never matters beyond that. Round 1 is the same transition from the virtual state A_0(1) = MANY, A_0(x ≠ 1) = NONE.

The transition is computed person by person with a sliding window: for person p, scan S_p maintaining the count of start positions i in [j−k+1, j−1] whose value x is usable by p (A_t(x) = MANY, or A_t(x) = {p′} with p′ ≠ p); if the count is positive, p contributes to A_{t+1}(S_p[j]), merged with the same cap. Each round costs O(Σ|S_i| + V) with V = 2×10⁵; at most max r_j ≤ 100 rounds are computed, stopping early if a round is empty.

## Verification

Sample reproduces all seven answers. 200 random small instances (n ≤ 4, |S_i| ≤ 6, values ≤ 4, k ≤ 4, queries up to r = 5) against an exhaustive game search over (value, last person) states: 0 mismatches. Performance: a dense worst case (Σ|S_i| = 2×10⁵, values in [1, 50], all 100 rounds alive, q = 10⁵) runs in ~0.16 s on a shared VM.

# PL21J — Just Skip It

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL21J). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Each video load shows no ad with probability p₀% (p₀ > 0), a skippable ad (skipped after 5 s) with probability p₅%, a non-skippable ad of 15 s or 20 s with probabilities p₁₅%, p₂₀% (at least one of the two is 0), or a 6-second bumper ad with probability p₆%. Justin sees the ad type instantly and may refresh instead, which costs 1 second and redraws with the same probabilities. Find the minimum expected waiting time before the video can be watched.

## Answer

`solution.cpp` (C++17). In an optimal strategy an ad is watched if and only if its length is at most 1 + E, where E is the optimal expected remaining time — so the optimal policy is a threshold policy. For a threshold τ (watch ads of length ≤ τ, refresh longer ones), the expected time satisfies E = (Σ_{t≤τ} p_t·t + P(t>τ)) / P(t≤τ or no ad). The answer is the minimum of E(τ) over τ ∈ {0, 5, 6, 15, 20}, which covers every possible acceptance set.

## Verification

Both samples reproduce (1.0; 4.625). The threshold restriction was verified against all 16 subset policies on 300 random probability vectors — the threshold minimum always equals the all-subsets minimum.

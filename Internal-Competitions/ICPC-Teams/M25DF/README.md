# M25DF Game Addict

Source: [HKOI Online Judge — M25DF](https://judge.hkoi.org/task/M25DF) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Bob's stamina is capped at N and starts full. A round starts every G seconds (at times 0, G, 2G, …), costs X stamina, and can only start if his stamina is at least X at that moment. While stamina is below N, a recovery timer runs: every R seconds of it restores Y stamina (capped at N, timer then restarts; if stamina reaches N the timer pauses until stamina drops again). A recovery landing exactly on a round start is processed first. For each test case (T ≤ 10⁵; N, X, Y ≤ 10⁶, G, R ≤ 10⁶, with the sums of N, of G and of R each ≤ 2×10⁶), output the number of consecutive rounds Bob can play, or −1 if he can play forever.

Sample: `7 2 1 5 3` → 8; `7 2 2 5 3` → −1; `100 40 20 10 10` → 4; `1000000 1 999999 1 1000000` → 999999000001.

## Answer

[solution.cpp](solution.cpp). Track the state (s, τ) just after a round. The first round always succeeds and leaves the distinguished state (N−X, 0); any later refill to full during a gap returns the process to exactly that state, so a refill after round 1 means a cycle — infinitely many rounds. In one round-step the timer completes m = ⌊(τ+G)/R⌋ recoveries; the round fails iff s + mY < X. The τ-orbit from 0 has period L = R/gcd(G, R), over which the stamina change is the constant D = Y·(G/g) − X·(R/g). The first period is simulated step by step (a refill ⇒ −1; a failure gives the count); if it completes with D ≥ 0 the answer is −1 (D = 0 repeats the start state; D > 0 only raises later checks and forces a refill). If D < 0, no refill can occur after the first period, so whole periods are skipped by division down to the failing period, which is simulated step by step. Validated against a per-second event simulation on 300 tiny cases and a per-round step simulation on 120 medium cases, plus all four samples including the 10¹²-scale one.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

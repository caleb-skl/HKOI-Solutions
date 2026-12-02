# PL17E — Expected Score

Source: La Salle–Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL17E). Time limit 1.000 s, memory 256 MB. (The problem statement is © La Salle-Pui Ching Programming Challenge.) The group list gives this task the stale title "Simple Calculator II (2006 P.C.)"; the page title is "Expected Score" and governs.

## Problem

2N chests hold the numbers 1..N, each exactly twice. R is the total number of rounds: R − 1 rounds have been played (each described by the two chests opened and their numbers; a round scores the number if the two match, else 0), and Hackson plays one final round, choosing any two different chests. His final score is the maximum score over all rounds. He knows everything revealed and plays to maximise the expected final score. Output that expectation (1 ≤ N ≤ 10^5, 1 ≤ R ≤ min(N, 100)).

## Answer

`solution.cpp` (C++20). Let S0 be the best past score and U the number of unopened chests. Only three kinds of final-round choice can beat S0: take a fully-known pair of value v (gain max(0, v − S0) for certain); pair a known singleton v with an unknown chest (its mate is exactly one of the U unknowns, gain max(0, v − S0)/U); or pair two unknown chests (each value w with both copies unseen matches with probability 1/C(U, 2), gain Σ max(0, w − S0)/C(U, 2)). The answer is S0 plus the largest gain.

## Verification

All three samples reproduced (3; 0.5; 13/6 ≈ 2.166667). Random small instances match a brute force that enumerates every consistent assignment of the unknown chests and every pair choice.

# S182 — Tournament

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S182). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

**Variant note.** This page rotates: during research on 1 Dec 2026 the screenshots consistently showed the problem below, while the text extraction of the first two loads showed a different problem (an N-team ranking task whose extracted samples are internally inconsistent — its Sample 1 output cannot follow from its own rules). From the third load on, text and screenshots agreed on the problem below, which is the one implemented here, per the archive's live-last self-consistent variant policy.

## Problem (implemented variant)

Three teams Alpha, Beta, Gamma play a single round-robin. A win is worth W points, a draw D points to each team (0 ≤ D ≤ W ≤ 5). Given each team's total points, goals scored and goals conceded (goals up to 10^9), reconstruct any consistent set of three match results `X x - y Y`, or output `Impossible`.

## Answer

`solution.cpp` (C++20) enumerates the 3³ = 27 outcome patterns (win/draw/loss per match). A pattern fixes all three points totals, which are checked against the input. The six goal totals then leave one degree of freedom: with t = Alpha's goals against Beta, every other goal count is a linear function of t (the sixth equation reduces to total scored = total conceded, checked up front). Non-negativity of all six counts and the three score comparisons of the pattern each give bounds on t (a draw pins t to a single value); if the intersection is non-empty, any t in it yields a valid reconstruction.

## Verification

Both judge samples reproduced (the second is `Impossible` because Alpha's 3 goals exceed the 2 goals Beta and Gamma conceded in total). 200 random small instances match brute-force enumeration over all match scores, and every non-`Impossible` output was re-verified against the input totals.

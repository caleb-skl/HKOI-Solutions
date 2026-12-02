# PL21G — Gold Medal Bout

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL21G). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

A table-tennis match is best of seven (first to 4 games); a game is won at 11 points, or after 10–10 by a two-point lead. Given only the total points P1, P2 (each ≤ 1000) and the match winner W, construct any set of per-game scores consistent with the totals and the winner, or output −1 if impossible.

## Answer

`solution.cpp` (C++17). Try each possible number g ∈ {0, 1, 2, 3} of games won by the match loser (the match winner takes 4, and listing the loser's games first makes the winner's 4th win the last game automatically). Relative to the base scores (11, 0) per winner's game and (0, 11) per loser's game, the winner needs Rw = Pw − 44 extra points and the loser Rl = Pl − 11g, where each game contributes one of:

- winner's game: (0, t) for 0 ≤ t ≤ 9 (a regular 11–t win), or (s, s + 9) for s ≥ 1 (a deuce win (s + 11)–(s + 9));
- loser's game: (t, 0) for 0 ≤ t ≤ 9, or (s + 9, s) for s ≥ 1.

A DP over the games tracks reachable (rw, rl) pairs — regular moves are row/column windows of width 10, deuce moves are prefix queries along diagonals — and the choices are reconstructed backwards into explicit game scores.

## Verification

The three sample constructions' totals and legality check out (the judge accepts any valid construction), and sample 4 gives −1. A legality checker (point sums, legal game finals, no early match end, winner has 4 games) passed on all outputs over edge cases and 60 random small inputs, and the feasible/infeasible verdicts agree with an independent naive DP on all small cases.

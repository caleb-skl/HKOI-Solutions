# PL18F — Final Fixture

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL18F). Time limit 2.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

N ≤ 5000 teams (N even) are paired up for one final fixture each. Every team has current points P_i, goals scored S_i and conceded C_i (possibly inconsistent — use as given). Every non-negative integer scoreline is possible in every game. Teams are ranked by points, then goal difference, then goals scored, with no further tiebreaker; a team's rank is 1 + (number of teams ranked higher). For each team, output its best and worst possible final rank.

Samples include N = 2 with (P, S, C) = (3, 100000, 0) vs (0, 0, 100000) → both teams "1 2", and a 10-team Hong Kong Premier League table whose ranks are all forced except for two swapped pairs.

## Answer

`solution.cpp` (C++17). Because scorelines are unbounded, goal margins can be made arbitrarily large in a chosen direction, which collapses the tiebreakers:

- **Best rank of X:** X wins its game by an enormous margin, finishing on P_X + 3 points with goal difference and goals scored beyond every other team. Another team can then finish above X only on points, i.e. with final points > P_X + 3. X's opponent gets 0 points from the game; each other pair independently chooses the outcome (win/draw/loss: points 3-0, 1-1, 0-3) that minimises the number of its two members exceeding P_X + 3.
- **Worst rank of X:** X loses by an enormous margin, staying on P_X points with goal difference below everyone. Another team finishes above X iff its final points are ≥ P_X (a points tie is then always breakable in the other team's favour via goal difference). X's opponent gains 3 points; each other pair chooses the outcome maximising the number of members reaching P_X.

Pairs are independent in both directions, so each team is processed in O(N), O(N²) overall.

## Verification

All four samples reproduce. 60 random small instances (N ∈ {2, 4, 6}, small points/goals) against brute force over scorelines 0–3 per team plus huge-margin options (100-0, 0-100, 100-99, 99-100): 0 mismatches.

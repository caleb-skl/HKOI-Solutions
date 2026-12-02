# PL18L — Labyrinth

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL18L). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

A 3 × W grid (W ≤ 100) has special squares A = (1, a), B = (3, b) and X = (2, 1). Place obstacles on any other squares so that dist(A, X) = dist(B, X) < ∞ (4-directional movement), or report Impossible. Any valid grid is accepted.

Samples: (1, 1, 1) → Possible; (4, 3, 2) → Impossible; (3, 3, 1) → Impossible; (9, 3, 7) → Possible.

## Answer

`solution.cpp` (C++17). The exact feasibility characterisation is:

**Possible iff a = b, or a ≡ b (mod 2) with min(a, b) ≥ 2 and a + b ≥ 8.**

- Parity is necessary by the chessboard colouring (dist(A, X) ≡ a, dist(B, X) ≡ b mod 2). If a = 1 (resp. b = 1), that side is adjacent to X and its distance is forced to 1, so only (1, 1) works on that side.
- Construction for a = b: no obstacles (both distances equal a = b).
- Construction for a < b (the other case symmetric): block (1, 1) and every middle-row cell except (2, g), where g = (a + b − 2)/2 (an integer by parity, and 3 ≤ g ≤ W − 1 follows from a + b ≥ 8 and a, b ≤ W). With both of X's near doors on A's side closed, A must cross to the bottom row at column g and enter X through (3, 1): (g − a) + 2 + (g − 1) + 1 = b steps. B simply walks the bottom row in exactly b steps, and neither side has a shorter route (the gap cell (2, g) only leads back, and (1, 1) is blocked).

## Verification

The characterisation was verified exhaustively for all W ≤ 8 by enumerating every obstacle subset (one BFS per subset settles all (a, b) pairs simultaneously): the feasible set matches the rule exactly, including the exceptional pairs (2, 6), (3, 5), (4, 6) and the infeasibility of (2, 4). The construction was additionally checked by BFS for all 338,350 triples (W, a, b) with W ≤ 100: every grid it outputs has dist(A, X) = dist(B, X) < ∞. All four samples are answered consistently (samples 2 and 3 Impossible; samples 1 and 4 Possible with valid grids — the grid for sample 4 differs from the printed one, which the problem allows).

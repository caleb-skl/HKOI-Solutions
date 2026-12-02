# PL18A — Ambidexterity

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL18A). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Nai writes at L characters per minute with his left hand and R with his right (1 ≤ L, R ≤ 100). Given P (50 ≤ P ≤ 100), he is ambidextrous if the weaker hand's speed is at least P% of the dominant hand's speed, or if L = R. Otherwise output Left-handed or Right-handed according to the dominant hand.

Samples: (18, 37, 50) → Right-handed; (19, 37, 50) → Ambidextrous; (100, 99, 100) → Left-handed.

## Answer

`solution.cpp` (C++17). Integer comparison only: ambidextrous iff min(L, R) · 100 ≥ P · max(L, R) (this also covers L = R, since P ≤ 100); otherwise the larger of L, R decides.

## Verification

All three samples reproduce.

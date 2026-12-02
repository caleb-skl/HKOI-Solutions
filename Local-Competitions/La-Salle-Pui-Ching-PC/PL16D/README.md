# PL16D — Archery

Source: La Salle–Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL16D). Time limit 1.000 s, memory 64 MB. (The problem statement is © La Salle-Pui Ching Programming Challenge.) The group list title "A Mathematical Problem" is stale; the page title is "Archery" and governs.

## Problem

Yuju and Yerin each shoot N arrows (1 ≤ N ≤ 100). Each score is M (0 points), 1–9, 10 (outer ten, 10 points) or X (inner ten, 10 points). The higher total advances; ties are broken by more 10s (X included), then by more Xs; if still tied, a shoot-off is required. Output "Yuju", "Yerin" or "Shoot-off".

## Answer

`solution.cpp` (C++20): compute (total, #10s including X, #Xs) for each contestant and compare lexicographically.

## Verification

All three samples reproduced (Yuju on points 29–28; Yerin on points 6–5; Shoot-off at 35–35 with two 10s and one X each).

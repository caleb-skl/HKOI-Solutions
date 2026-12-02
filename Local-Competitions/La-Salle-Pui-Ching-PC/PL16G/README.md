# PL16G — Monorail

Source: La Salle–Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL16G). Time limit 1.000 s, memory 64 MB. (The problem statement is © La Salle-Pui Ching Programming Challenge.) The group list title "Sum of Cubes" is stale; the page title is "Monorail" and governs.

## Problem

Place all N straight and M curved track tiles (0 ≤ N, M ≤ 100, N + M > 0) in a grid of at most 100×100 so the tracks form one single loop, or output Impossible. Tiles: '-' connects W+E, '|' N+S, 'r' E+S, '7' W+S, 'L' N+E, 'J' N+W.

## Answer

`solution.cpp` (C++20). A loop is an orthogonal simple polygon, so its turn count M is even, at least 4, and an all-curve cycle is only the 2×2 block; hence feasibility is exactly: N, M both even, M ≥ 4, and N ≥ 2 when M ≥ 6. Construction: start from a rectangle (M = 4) or an L-shaped hexagon (M = 6) holding N + 2t spare straights, then apply t "dent" moves (t = (M−4)/4 resp. (M−6)/4): reroute a whole straight run one step sideways, converting its two end cells to curves and adding two new curve cells — (ΔN, ΔM) = (−2, +4) — while creating a new straight run one step deeper, so dents cascade. The solver tries runs longest-first (with sub-segments and both sides) and, for the L base, every (a, b) split of the perimeter plus transposes, keeping the first base that admits all t dents.

## Verification

All three samples are consistent (the solver's own grids differ from the printed ones, which is allowed — any valid loop counts; input 6 2 gives Impossible). An independent checker validated the output for every (N, M) pair with 0 ≤ N, M ≤ 100: exact tile counts, matched connections, a single cycle covering all tiles, grid within 100×100, and Impossible exactly on the infeasible set characterised above.

# S084 — Defense Line

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S084). Time limit 1.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On an N×N grid (N up to 200,000), each city belongs to the castle (A or B) it is Euclidean-closer to, or to the boundary if equidistant. Output all boundary cities, then each castle's defense line: its cities (excluding the castle itself) sharing an edge with a city of the other side or the boundary.

## Answer

`solution.cpp` (C++20). Comparing squared distances gives the linear form F(x, y) = 2(Dx·x + Dy·y) − (xB² + yB² − xA² − yA²) with Dx = xB − xA, Dy = yB − yA: the sign of F classifies every city. Boundary and defense cities lie in a bounded strip around the dividing line (O(N) cells), enumerated row by row with integer interval arithmetic on F; row-edge cells are checked directly since one horizontal neighbour is missing there. Note the asymmetry: A-defense is helped by the largest neighbour increment of F, B-defense by the smallest. Lists are sorted by (x, y), as in the samples. The Dx = 0 case (whole rows share a class) and the degenerate A = B case (every city boundary) are handled separately.

## Verification

Both samples reproduced exactly. 472 random small grids match brute-force classification of every cell (boundary and both defense lines compared as sets) — the random tests caught and fixed an increment-direction bug for Dy < 0.

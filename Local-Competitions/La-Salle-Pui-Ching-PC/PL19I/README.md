# PL19I — Ice-cream Sampler

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL19I). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

The 100 flavours sit in cells around a rectangular counter (the layout is given only as a diagram in the statement). Given 10 chosen flavour numbers (non-decreasing, duplicates allowed), find the minimum walking distance for staff who start at the Order point, walk only vertically or horizontally, visit the cells of all chosen flavours, and finish at the Pick Up point.

## Answer

`solution.cpp` (C++17). The diagram was read cell by cell (enlarged crops plus a pixel scan of the grid lines): the counter is a 6×20 grid (columns 0..5, rows 0..19); the flavours occupy the 48 perimeter cells — corner cells hold 4 flavours, other flavour cells hold 2 — the Order point is cell (0, 7) and the Pick Up point is cell (0, 12). The interior is walkable, so distances are Manhattan. Flavour numbers run up the left column from (0, 6), across the top row, down the right column, across the bottom row, and back up the left column to (0, 8), skipping the Order and Pick Up cells. The solution builds the flavour→cell table by walking that ring, collapses the chosen flavours to at most 10 distinct cells, and runs a Held–Karp DP over subsets for the shortest Order → all cells → Pick Up route.

## Verification

Both samples reproduce (37 and 15). The extracted layout also reproduces every leg of the sample-1 route in the diagram (1, 3, 5, 4, 7, 2, 1, 11, 3 — the first research pass read two legs as 5 and 6 instead of 4 and 7, which cancels in the total; the pixel-verified reading puts flavour 24 in cell (4, 0)). 30 random inputs (≤ 6 distinct cells) against brute-force permutation enumeration using an independently transcribed layout: 0 mismatches.

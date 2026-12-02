# PL22C — Carpark

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL22C). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

On an N × M grid (2 ≤ N, M ≤ 100) surrounded by roads, tile parking spots (1 × 2 dominoes, each with a unique label) so that spots cover at least 80% of the cells and every spot is accessible: it touches the boundary, or it is adjacent to a non-spot (road) cell whose connected road region reaches the boundary. Output any valid layout.

## Answer

`solution.cpp` (C++17). Make every column c with c ≡ 4 (mod 5) a road column. The remaining columns form strips of width 4 plus a final strip of width in {0, 1, 2, 3, 4}. Inside a strip, tile column pairs horizontally in every row; an odd-width strip's last column is tiled vertically. Every horizontal domino has a cell next to a road column or on the boundary, and every vertical domino lies in the grid's last column (a boundary column), so all spots are accessible; road columns are all boundary-connected. Road columns use ⌊M/5⌋ ≤ M/5 of the cells. When N is odd, a vertical strip column leaves one extra road cell; the only tight case is M ≡ 1 (mod 5) with N = 3, so the program transposes the construction when N is odd and M is even, and for both odd it picks the orientation with fewer zeros — the two bad cases (N = 3, M ≡ 1 mod 5 and its mirror) cannot occur together, so coverage ≥ 80% always holds.

## Verification

The sample size (4 × 9) yields a valid layout. A full checker (domino validity, coverage ≥ 80%, boundary/road connectivity, accessibility of every domino) passes for **all** 9,801 pairs (N, M) with 2 ≤ N, M ≤ 100.

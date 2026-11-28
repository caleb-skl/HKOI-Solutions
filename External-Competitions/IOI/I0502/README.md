# I0502 - Domino

Source: HKOI Judge — IOI 2005 "Domino" (External Competitions / IOI). Output-only task.

## Problem

An n × m board (1 ≤ n, m ≤ 100, n·m even) has fields numbered row by row from 1. Some pairs of adjacent fields are separated by a line (l such pairs, 0 ≤ l ≤ 5,000). Tile the board completely with dominoes, each covering two adjacent fields not separated by a line; a tiling is guaranteed to exist. The judge version has 20 external input files and expects a zip with dom1.out … dom20.out, each output holding (n·m)/2 lines of field-number pairs. The input files are not part of this archive.

## Sample

For the page's 4 × 5 sample board with 9 separating lines, one valid tiling is the 10 pairs it prints (each field covered once, every pair adjacent, no pair crossing a line).

## Answer

See `solution.py`: a solver that reads one instance from standard input and prints a tiling, computed as a perfect matching in the grid graph with the separated adjacencies removed (Hopcroft–Karp on the black/white bipartition). Verified on the sample board and on random boards with a planted tiling (every output checked field by field).

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.

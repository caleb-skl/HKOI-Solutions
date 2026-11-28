# I9621 - Sorting a Three-Valued Sequence

Source: HKOI Judge — IOI 1996 "Sorting a Three-Valued Sequence" (External Competitions / IOI). Time limit 1.000 s; memory limit 256 MB.

## Problem

A sequence of N values (1 ≤ N ≤ 1000), each 1, 2 or 3, is to be sorted into non-decreasing order using only swaps of two positions. Output the minimum possible number of swaps L, followed by L lines each giving one swap as two 1-based positions, in the order performed.

## Sample

For `2 2 1 3 3 3 2 3 1` the minimum is 4 swaps (the page's sequence 1 3 / 4 7 / 9 2 / 5 9 sorts it).

## Answer

See `solution.py`: count how many of each value belong in each of the three zones of the sorted array. Mirror-image misplacements (a 2 in the 1-zone against a 1 in the 2-zone, and so on) are fixed by one direct swap each; the remaining misplacements form 3-cycles, each fixed by two swaps — provably minimal. Verified on the sample (4 swaps, array sorted) and against BFS-computed minima on random small arrays.

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.

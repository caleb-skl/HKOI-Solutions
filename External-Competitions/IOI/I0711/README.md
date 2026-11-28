# I0711 - Aliens

Source: HKOI Judge — IOI 2007 "Aliens" (External Competitions / IOI). Grader/function task; the judge restricts submissions to C/C++/C/Pascal. Time limit 1.000 s; memory limit 64 MB.

## Problem

A meadow of N × N cells (15 ≤ N ≤ 2·10⁹) contains a formation shaped like the shield of the Croatian coat of arms: a 5×5 chessboard whose every square is an M × M block of cells (M odd, ≥ 3, unknown), with the 13 red squares (the colour of the corners and the centre) flattened and the 12 white squares untouched. You are given one flattened cell (X0, Y0). Implement `findCenter(N, X0, Y0)`: it may call `examine(X, Y)` (1 if the cell is flattened, else 0) at most 300 times, and must finish by calling `solution(XC, YC)` with the centre cell of the formation — the middle cell of the central block. There are no sample tests.

## Answer

See `solution.py` (Python port of the procedure, with the grader functions passed in): the flattened run through (X0, Y0) along its row is exactly one block wide, so exponential-then-binary search for the run's ends (the pattern is monotone inside the search bracket) yields M. Probing the centres of the blocks two steps away in the same row — and four steps when the answer is ambiguous — identifies which of the five block columns contains X0; the same procedure vertically gives the block row, and the centre follows. Verified against a simulated grader on 300 random formations (worst case 37 examine calls, limit 300).

---
Statement summary based on the HKOI Judge task page. Copyright IOI 2007 organizer. Task used under fair use as a license was not specified.

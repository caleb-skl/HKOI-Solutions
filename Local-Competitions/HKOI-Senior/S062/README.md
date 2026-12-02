# S062 — Toggle

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S062). Time limit 3.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On a board with A columns and B rows (A, B ≤ 26) of black/white cells, toggle rows or columns to make the board all white in as few operations as possible. The stated scoring counts the white cells after the sequence (full marks only for all white; zero below half), so the solver maximises the final white count.

## Answer

`solution.cpp` (C++20). Toggling each line at most once, cell (i, j) ends as board[i][j] ⊕ R_i ⊕ C_j. Enumerate the column pattern C over the smaller dimension (the board is transposed if helpful), fixing C_0 = 0 since a pattern and its complement give the same white count; each row then greedily takes the better parity, contributing max(pc, A − pc) whites for pc = popcount(row ⊕ C). Identical rows are grouped. Between the best pattern and its complement, the one with fewer operations is output — for an exactly solvable board this is the minimum-operation all-white solution. The input's first line is read as "A B", or as a lone integer meaning A = B (as in the sample).

## Verification

The sample (toggle column C, then row 3) is reproduced in effect — 2 operations, all white. 150 random small boards: simulating the emitted operations always attains the brute-force maximum white count over all 2^(A+B) patterns, and whenever the board is solvable the operation count equals the brute-force minimum.

# T112 Tetrisudoku

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T112). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On a field of width 6 and infinite height, N ≤ 1000 pieces fall one by one. Each piece is a 2 × 3 block containing the numbers 1 to 6 once each. A piece may be shifted horizontally before landing (offset 0–3); once it lands, each of its three columns slides down independently until it rests on that field column's stack or the floor. For each column, if the piece's lower-row number equals the number on the cell directly below it (which must belong to an earlier piece; the floor does not count), one point is scored. Pieces never disappear. Output the maximum total score. Time limit 1 s, memory 64 MB.

Sample: pieces (4 5 6 / 1 2 3) then (3 4 2 / 5 6 1) → 2 (the second piece at offset 1 puts its lower row 5, 6, 1 over 5, 6 and the floor).

## Answer

Because the columns slide independently after landing, column heights never interact: a field column's future depends only on its current top value. The whole state is therefore the six column tops, each in {0 (empty), 1..6} — at most 7^6 = 117,649 states. The DP processes pieces in order; from each reachable state it tries all four offsets, adding one point per column whose previous top equals the piece's lower-row value, and replacing the covered columns' tops with the piece's upper-row values. Only reachable states are expanded.

Validation: the sample reproduces, and 25 randomised small games (N ≤ 7) match an exhaustive placement search with explicit stack simulation. Nothing was submitted to the judge; solutions are written and tested locally only.

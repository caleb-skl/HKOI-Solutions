# J031 Be Jewelled

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J031). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On a 9×9 jewel board with no three-in-a-row already present, one swap of adjacent jewels (considered as right or down from a cell) may create scoring jewels: all cells in any horizontal or vertical run of three or more equal letters after the swap, a cell in both a horizontal and a vertical run counting once. With n scoring jewels the score is 5 × 3^(n−3). Output the maximum score and every move achieving it, sorted by row, then column, then down before right, as "(r, c) d" / "(r, c) r" — or "No move".

## Answer

Try all 144 candidate swaps; for each, mark the runs of length ≥ 3 in the swapped board, count the distinct marked cells, and score by the formula. Since no runs exist before the swap, every scoring run passes through a swapped cell, so n ≤ 25 and the score fits comfortably in 64-bit.

Validation: both samples reproduce (135 with moves (6, 2) d, (7, 1) r, (9, 8) r; and "No move" for the alternating board), the page's six worked-example move scores all check out against the formula, and 40 random run-free boards agree with an independent brute force on the score and the full best-move list. Nothing was submitted to the judge; solutions are written and tested locally only.

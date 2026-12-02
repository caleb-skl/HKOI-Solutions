# J063 Sudoku

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J063). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Solve a 9×9 Sudoku (digits 1–9 once in every row, column and 3×3 region; 0 marks an empty cell). The statement promises the test puzzles have only the centre region empty and everything else filled, but the output contract is general: print any solution, or "No solution" if there is none.

## Answer

A general backtracking solver: givens are loaded into row/column/box bitmasks (a duplicate given means "No solution" at once), then depth-first search always branches on the empty cell with the fewest candidates. This handles the promised centre-only puzzles instantly and arbitrary puzzles as well.

Validation: the sample reproduces exactly, 30 generated puzzles (centre-blanked and randomly blanked versions of known solutions) are completed validly and consistently with the givens, and a puzzle with conflicting givens is correctly rejected. Nothing was submitted to the judge; solutions are written and tested locally only.

# J233 Mechanical Grid

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J233). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Sort a 2 × N grid holding the numbers 1…2N (sorted means each row increases left to right and each column increases downward, i.e. row 1 becomes 1…N and row 2 becomes N+1…2N) using subgrid rotations: a chosen rectangle is rotated clockwise until it fits its footprint again. Scoring per test case: at most ⌊2.5N⌋ operations earns 100%, at most 3N earns 70%, at most 6N earns 50%, and up to 10⁵ operations earns 45%.

## Answer

A rotation is 90° for a square subgrid and 180° otherwise, so a 1 × k rotation reverses a row segment, a 2 × 1 rotation swaps a column, and a 2 × k rotation turns the block upside down. The construction places values in increasing order. For v = 1…N: v lies in the unplaced region; if it is in row 1 at column c ≥ v, one row-1 reversal over [v, c] puts it home; if it is in row 2 at column c, one row-2 reversal over the segment between c and v brings it to (2, v) and one column swap lifts it to (1, v). Row 1 is then exactly 1…N and row 2 holds {N+1…2N}, so each big value is placed with a single row-2 reversal. The total is at most 3N operations (the 70% tier), and typically well under ⌊2.5N⌋.

Validation: both sample inputs produce valid sorting sequences (verified by simulating the rotations), and 120 random grids with N up to 12 all sort correctly within 3N operations. Nothing was submitted to the judge; solutions are written and tested locally only.

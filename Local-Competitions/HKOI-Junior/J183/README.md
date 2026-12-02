# J183 Shortest Path

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J183). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

On an N × M board (up to 10⁹ × 10⁹), a move shifts the piece any positive number of cells in one direction, where the distance must be 1 or a multiple of K (K ≤ 1000), staying on the board. Find the minimum number of moves from S to E and output such a sequence.

## Answer

The two axes are independent 1D problems. On a line of length L from s to e (assume s < e), write d = e − s = qK + r. The optimum is the best of: a single jump when r = 0 or d = 1; the undershoot qK followed by r single steps, which is always feasible; all single steps (only competitive for small d); and the overshoot family — a total forward jump of (q + 1)K combined with K − r backward single steps, arranged either as one jump with the backward steps split around it (using the slack on both sides) or as two jumps with the backward steps in the middle (sample 2's right 4, left 1, right 4). The solver generates these candidate constructions, verifies each by simulation against the board bounds, and takes the shortest; the s > e case is solved by swapping the endpoints and reversing/negating the moves.

Validation: both samples reproduce (2 and 3 moves), and 150 random small boards agree with BFS optima, with every emitted sequence re-checked for legal step sizes, board bounds and the correct endpoint. Nothing was submitted to the judge; solutions are written and tested locally only.

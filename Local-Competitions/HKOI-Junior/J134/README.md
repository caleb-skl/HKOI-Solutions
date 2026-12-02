# J134 Lucky Rainbow

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J134). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A W × H target is painted with colours A, B, ... (prizes T_i) on a white (Z) background; the grid is given top row first, with (0, 0) at the bottom left. R square tokens of side L land with bottom-left corners at real coordinates (X_i, Y_i). A token wins its colour's prize iff it lies entirely within the target and overlaps no colour other than its own (the white background included as a spoiler). Output the total prize. W, H ≤ 1000, R ≤ 10000.

## Answer

Coordinates are parsed as exact fractions from their decimal text, so cell-overlap tests are exact: a token covers cells i with i < X + L and i + 1 > X (positive-area overlap), giving an axis-aligned cell rectangle via floor/ceiling division. One 2D prefix sum per colour then checks in O(1) whether every cell of the rectangle is the colour of its corner cell (and that colour is not Z).

Validation: the sample reproduces (35), and 150 random small targets with fractional token positions agree with a brute-force check using exact rational arithmetic. Nothing was submitted to the judge; solutions are written and tested locally only.

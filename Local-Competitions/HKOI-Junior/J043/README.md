# J043 Reversi

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J043). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given an 8×8 Reversi board (B, W, .), compute the maximum number of Black pieces a single White move can capture: placing a White piece on a vacant square captures, in each of the 8 directions, any maximal run of Black pieces that is terminated by a White piece.

## Answer

For every vacant square, walk each of the 8 directions counting consecutive Black pieces; if the walk ends on a White piece with at least one Black counted, add the count. Take the maximum total over all squares (0 when no move captures anything).

Validation: the sample reproduces (2, matching the page's own move table), and 60 random boards agree with an independent capture counter. Nothing was submitted to the judge; solutions are written and tested locally only.

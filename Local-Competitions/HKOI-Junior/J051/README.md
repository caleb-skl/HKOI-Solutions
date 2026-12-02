# J051 Pattern Matching

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J051). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Find the N × N sub-image of the M × M scene whose pixel sum is closest to the pattern image's sum (minimising the absolute difference of sums). Output its top-left corner (1-indexed), breaking ties by smallest row, then smallest column.

## Answer

Compute the pattern sum directly and every window sum from a 2D prefix sum over the scene, then scan all top-left corners in row-major order keeping the strict minimum — the scan order plus strict inequality implements the tie-breaking exactly.

Validation: the sample reproduces (3 2, difference 7), and 60 random small images agree with direct per-window summation. Nothing was submitted to the judge; solutions are written and tested locally only.

# M1805 Heart Shaper

Source: [HKOI Online Judge — M1805](https://judge.hkoi.org/task/M1805) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Given an R×C bitmap (R, C ≤ 2000) and a parameter x, find the minimum number of pixels to toggle so the bitmap is exactly one heart outline of parameter x (width 4x+1, height 3x+1, 8x pixels), placed anywhere it fits.

Sample: a 5×5 grid with x = 1 → 8.

## The heart outline

The shape is defined only by the statement's diagrams. It lies on six diagonal segments: two "^"s over rows 0..x (anti-diagonals r+c = x and 3x; main diagonals c−r = x and 3x) and a "v" over rows x..3x (c−r = −x; r+c = 5x), meeting at six joint pixels. This rule reproduces the printed n = 1 and n = 2 diagrams exactly and the n = 3 diagram except two entries: the transcription of rows 0 and 6 of the n = 3 diagram (taken from a screenshot by pixel measurement) puts the right-side pixel at column 7, but rows 1–2 pin the right apex at column 3x = 9 (arms at 8, 10 and 7, 11) and the v is symmetric, so those two entries are measurement artefacts and the symmetric rule is used.

## Answer

[solution.cpp](solution.cpp). Toggling cost = totalOnes + 8x − 2·(grid 1s covered by the heart), so maximise coverage. Prefix sums along both diagonal directions give each placement's coverage in O(1) (six segment sums minus the six double-counted joints). Verified against a naive placement scan, with the pattern itself checked against the diagrams as above.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

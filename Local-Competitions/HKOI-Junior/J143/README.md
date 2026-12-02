# J143 Power Socket

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J143). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A wall of size W × H has N holes at given coordinates. The plug, upright, occupies six cells — (0,0), (1,0), (3,0), (4,0), (2,2), (2,3) relative to its 5 × 4 bounding box: a bottom row of four with a gap in the middle and a two-cell stem above the gap. The plug may be rotated. Count the placements whose cells are all holes. N ≤ 50000.

## Answer

Generate the four rotations of the cell set (normalised to their bounding boxes), store the holes in a hash set, and for each rotation try every hole as the anchor for every cell of the shape, checking the other five cells in the set; each genuine placement is found once per its six cells, so the total is divided by 6.

Validation: both samples reproduce, and 150 random small walls agree with a brute-force scan of all placements. Nothing was submitted to the judge; solutions are written and tested locally only.

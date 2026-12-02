# J072 Little Stage

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J072). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Cover all given hot spots with an "H"-shaped stage: two parallel 1-wide bars of the same length, joined at their midpoints by a perpendicular 1-wide connector. The bars must cover an odd number of squares and be at least 3 long. Minimise the total area covered (the union of the three blocks), or print −1 if impossible.

Note on versions: the judge page was seen in two forms during research. An earlier-seen text lacked the odd-length/midpoint rules; the last-seen version (in both the page text and screenshots) has them, and it is the self-consistent one — the sample's diagram (connector on row 6, output 30) fits it exactly with bars of length 11 spanning rows 1–11 and union area 11 + 11 + 10 − 2 = 30, whereas the other version reaches 30 only by counting the two overlap squares twice. This solution implements the last-seen version.

## Answer

Fix an orientation: bars at columns y1 < y2 with connector row m. Every hot spot off row m must lie on a bar, so those spots involve at most two distinct columns. A column whose spots span ≥ 2 rows is in every candidate pair; a column lying in a single row m0 drops out only for m = m0. Counting single-row columns per row leaves only a few candidate rows m (a count filter), plus the centred placement when all spots lie in ≤ 2 columns. Each candidate is scored directly: the bar half-length is the farthest off-row spot, L = max(3, 2D + 1), and the area is 2L + (y2 − y1) − 1, with the one-column and one-row degenerate cases handled separately. Both orientations are tried.

Validation: the sample reproduces (30), and random small configurations agree with a brute force enumerating every H placement in a padded box. Nothing was submitted to the judge; solutions are written and tested locally only.

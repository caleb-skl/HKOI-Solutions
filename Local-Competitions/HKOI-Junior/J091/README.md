# J091 Set Union

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J091). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Two integer sets X and Y are given in the minimum-interval representation (disjoint, ascending integer intervals). Output the union Z in the same representation.

## Answer

Collect all intervals from both sets, sort by left endpoint, and sweep, merging any interval that overlaps the current one or is integer-adjacent to it (next.a ≤ current.b + 1): for integer sets, [1,3] and [4,5] together are the single interval [1,5], which the minimum representation requires.

Validation: the sample reproduces, and 100 random interval families agree with an explicit set-union computation. Nothing was submitted to the judge; solutions are written and tested locally only.

# J102 Quest for Polar Bear

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J102). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Green drives south (decreasing Y) from his house at (X0, Y0). N horizontal road segments, no two sharing a point, each run from (X1, Y) to (X2, Y). Whenever his southward path reaches a road segment (endpoints included), he must follow it to its end point, then continue south. Count the road segments he visits.

## Answer

Only levels below Y0 matter, processed in decreasing Y. At any one level the roads are disjoint, so at most one can contain his current X — found by binary search over the level's intervals (the input arrives sorted by Y, then X1). If a road contains X, count it and set X to its end point X2.

Validation: the sample reproduces, and 150 random configurations agree with a per-level linear-scan simulation. Nothing was submitted to the judge; solutions are written and tested locally only.

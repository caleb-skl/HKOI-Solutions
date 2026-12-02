# T134 The Forgotten Triangle

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T134). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Interactive. A non-obtuse triangle T with integer-coordinate vertices in [−B, B]² (1 ≤ B ≤ 10^9) and strictly positive area is hidden. The program first reads B. A query prints "Q X0 Y0 X1 Y1 X2 Y2" (a triangle P, coordinates fitting in signed 32-bit) and reads 1 if the common area of T and P is nonzero, otherwise 0. After at most Q queries (the statement guarantees Q ≥ 350) the program prints "A R", where R is twice the area of T. Sample (B = 1): queries about (0,0), (0,1), (−1,0) and (−1,1), (0,1), (−1,0) return 0 and 1, and the answer is "A 1" for T = (−1,1), (0,1), (−1,0).

Note: an earlier research pass mis-described this task (a different triangle with vertices on the axes and a "0 s n" answer format); the statement above is the verified one.

## Answer

All information comes from exact geometric tests built from slivers (long thin triangles). Two facts make them exact: two apex slivers over any strip cover every |y| ≤ (2^31 − 1)/2 > B at every point of the strip, so strip-membership tests are exact; and a sliver anchored at an extreme edge measures T's extent at that edge — the pointwise slope comparison 1/(LIM − t) < (edge slope), which holds because every edge endpoint has |coordinate| < LIM = 2^31 − 1, rules out false positives from arbitrarily gentle edges.

1. Wide-strip tests ("does T meet {x > k} in positive area", two slivers, monotone in k) with binary search give maxX and minX (31 steps each).
2. In the maxX strip, edge-anchored slivers binary-search the y-extremes of T ∩ {x = maxX}, recovering the vertex or vertices with x = maxX; likewise for minX. (Sentinel care: the searches run over [−B−1, B] and [−B, B+1] because an extreme can sit exactly at ±B.) Non-obtuseness implies every vertex attains an axis extreme value — a vertex attaining none would see the other two vertices in opposite open quadrants, making its angle obtuse — so at most one vertex is now missing.
3. A missing vertex attains maxY or minY (possibly sharing an extreme edge with a known vertex, which four single near-edge tests distinguish): a wide-strip search finds the extreme value and a near-edge sliver search inside the extreme strip finds the vertex's x-coordinate.

The area follows from the cross product of the three recovered vertices (computed in __int128). The worst case is about 345 queries, inside the guaranteed 350.

Validation: against a local mock interactor implementing the exact positive-area intersection test with integer arithmetic, the solver reproduced the sample (11 queries) and solved 174 randomised non-obtuse triangles (B from 1 to 10^9) plus 21 adversarial cases (boundary vertices, vertical/horizontal edges, right angles, edges dropping 1 over a run of 2·10^9, tall thin triangles) with no failures; the worst query count observed was 326. Nothing was submitted to the judge; solutions are written and tested locally only.

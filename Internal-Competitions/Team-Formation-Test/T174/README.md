# T174 Constellation

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T174). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Output-only. Each of the 10 cases gives N stars at integer coordinates and a vertex budget V. Output a polyline of exactly V vertices with integer coordinates in [−50, 50] (V lines of "x y", files const1.txt … const10.txt). A star counts as covered if it lies on any segment of the polyline (counted once). With P covered stars, a case scores 0% if P < V, 100% if P ≥ T (a case-specific threshold), and otherwise 10 · 10^((P−V)/(T−V)) percent. A polyline covering at least T stars is guaranteed to exist for every case.

## Answer

The filed optimiser (solution.cpp) seeds a polyline greedily and improves it by simulated annealing over the vertex sequence, maintaining per-star cover counts incrementally so each move is evaluated in time proportional to the affected segments. The outputs were produced by timed runs of this optimiser and every one was re-verified with an independent coverage checker (exact integer collinearity and bounding tests) before filing:

| Case | N | V | T | Covered | Score |
|------|---|---|---|---------|-------|
| 1 | 25 | 2 | 10 | 10 | 100% |
| 2 | 49 | 13 | 49 | 49 | 100% |
| 3 | 12 | 7 | 12 | 12 | 100% |
| 4 | 80 | 3 | 18 | 18 | 100% |
| 5 | 200 | 41 | 180 | 181 | 100% |
| 6 | 90 | 20 | 90 | 88 | ≈ 93.6% |
| 7 | 40 | 11 | 28 | 27 | ≈ 87.0% |
| 8 | 120 | 25 | 115 | 115 | 100% |
| 9 | 200 | 35 | 185 | 189 | 100% |
| 10 | 200 | 50 | 200 | 200 | 100% |

Estimated total ≈ 98.1/100. Only cases 6 and 7 fall short of full coverage (88/90 and 27/28); the remaining gap is a matter of optimiser time, not feasibility, since full coverage is guaranteed to exist. (A longer rerun improved case 8 from 113 to the full 115 after the first filing; cases 6 and 7 did not improve.) Outputs are archived only; nothing was uploaded to the judge.

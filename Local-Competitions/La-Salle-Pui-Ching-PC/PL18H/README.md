# PL18H — Handicap

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL18H). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

There are N ≤ 10⁵ handicap types; type i reduces a rating by D[i], with D strictly increasing (values < 10⁹). For each of Q ≤ 10⁵ matches between players rated X and Y (X ≤ Y), choose the handicap i minimising |Y − D[i] − X| subject to Y − D[i] > 0. Playing without a handicap is preferred whenever it ties for the smallest difference (including when no handicap is valid); among handicaps with equal difference the smallest index wins. Output the chosen index, or 0 for no handicap. (The page's output section says "N lines"; from context and the sample it is one line per match, i.e. Q lines.)

Sample: D = 2 3 5 10 100; matches (1,1), (1500,1501), (1500,1502), (1500,1504), (10,65) → 0, 0, 1, 2, 4.

## Answer

`solution.cpp` (C++17). With diff0 = Y − X, a handicap's difference is |diff0 − D[i]|, and validity is D[i] < Y. Since D is sorted, the best candidates are the valid D values bracketing diff0 (found by binary search). A handicap is output only when its difference is **strictly** smaller than diff0 (the no-handicap difference); on an exact split between the two bracketing values the lower one (smaller index) wins, which the candidate scan order gives for free. O((N + Q) log N).

## Verification

Sample reproduces. 300 random instances against brute force over all handicaps per query (applying the same tie rules): 0 mismatches.

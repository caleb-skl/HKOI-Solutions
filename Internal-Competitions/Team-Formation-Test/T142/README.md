# T142 Word Game

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T142). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given an n × n integer matrix (n ≤ 2500, values fit in 64-bit), count the substrings — contiguous runs of length at least 2 in a row (left to right) or a column (top to bottom) — that are good: for a substring s_1 … s_m, both endpoints satisfy s_1 ≤ s_i and s_m ≤ s_i for every interior position i. Substrings at different position sets count separately even if identical. Sample: the matrix 3 1 4 1 / 2 5 8 5 / 7 4 1 2 / 5 5 6 3 → 33.

## Answer

Each row and column is an independent 1-D problem. For a pair (l, r) with l < r in one line, goodness is equivalent to two nearest-smaller conditions: prevLess(r) ≤ l and nextLess(l) ≥ r, where prevLess(r) is the nearest position left of r holding a strictly smaller value, and nextLess(l) is the nearest position right of l holding a strictly smaller value. (a[r] is ≤ every interior element iff no element smaller than a[r] lies strictly between l and r, i.e. the nearest such element is at or left of l; symmetrically for a[l]. Equal values never block, which is why the comparisons are strict.) Both arrays come from monotone stacks in O(n). Counting is an offline sweep: move r from right to left, insert each l into a Fenwick tree once the sweep passes nextLess(l), and add the number of inserted l in [prevLess(r), r−1]. That is O(n log n) per line and O(n² log n) overall; the answer (≤ ~1.6·10^10) fits in 64-bit. Input is read with a fast scanner and all scratch buffers are reused across lines.

Validation: the sample reproduces (33), and the count matches a direct O(n³)-per-matrix brute force on 200 randomised small matrices with many tied values; an n = 2500 random instance completes in about 2 s on this machine, dominated by parsing its 130 MB of input text. Nothing was submitted to the judge; solutions are written and tested locally only.

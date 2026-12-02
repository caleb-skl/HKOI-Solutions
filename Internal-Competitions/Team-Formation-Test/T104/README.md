# T104 Stamp

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T104). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N stamps (2 ≤ N ≤ 100,000) with given prices (sorted non-decreasing, each ≤ 10,000) are placed, at most one per cell, into a rectangular container of arbitrary width and height; empty cells count 0. The price paid is the sum of the maximum stamp value in each row plus the sum of the maximum in each column. Minimise the amount paid. Time limit 1 s, memory 256 MB.

Sample: prices 1 2 3 4 5 → 18 (e.g. rows [1, 0], [5, 4], [2, 3]: row maxima 1 + 5 + 3, column maxima 5 + 4).

## Answer

Place the stamps in decreasing order b_1 ≥ … ≥ b_N. Each stamp either leads a new row, leads a new column, leads both (at their intersection, paying its value twice), or fills a free cell of the existing grid for free. Let F(r, c) be the minimum cost to fill an r × c grid completely. The last leader to complete the grid is stamp number (previous cells + 1), giving F(r, c) = min(F(r−1, c) + b_{(r−1)c+1}, F(r, c−1) + b_{r(c−1)+1}, F(r−1, c−1) + 2·b_{(r−1)(c−1)+1}) with F(0, 0) = 0. The answer is F(r, c) when rc = N, or F(r, c) plus one final leader (single or double) from any full grid whose next enlargement first reaches capacity at least N.

Validation: the sample reproduces, and 10 randomised tiny cases (N ≤ 6) match exhaustive enumeration of all grids and placements. Nothing was submitted to the judge; solutions are written and tested locally only.

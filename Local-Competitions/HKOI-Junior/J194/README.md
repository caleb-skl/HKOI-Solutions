# J194 Graffiti

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J194). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A triangular wall has rows 1…N, row i containing bricks (i, 1)…(i, i); brick (i, j) rests on (i+1, j) and (i+1, j+1). Alice has painted K bricks black. Bob may paint additional bricks black so that the wall is harmonious — for every brick not on the last row: black implies both bricks below are black, and white implies at least one brick below is white — minimising the number he paints. N ≤ 2×10⁹, K ≤ 1000.

## Answer

The two harmony rules together say a brick is black if and only if both bricks below it are black; inductively, (i, j) is black iff its entire descendant interval [j, j + N − i] on the last row is black. So the wall is determined by its last row, and the total number of black bricks equals the sum over maximal black runs of length ℓ in the last row of the triangular number ℓ(ℓ+1)/2. Alice's brick (x, y) forces the last-row interval [y, y + N − x] to be black; merging the forced intervals and leaving everything else white is optimal because the triangular cost is convex, so extending or merging runs never helps. The answer is the triangular sum over the merged forced intervals minus K.

Validation: all three samples reproduce, and 120 random small walls agree with a brute force over all last-row patterns. Nothing was submitted to the judge; solutions are written and tested locally only.

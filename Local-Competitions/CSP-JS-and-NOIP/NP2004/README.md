# NP2004 方格取數 (Grid Number-Taking)

Source: CSP-JS-and-NOIP group, NP2004. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP2004 — standard I/O. Limits: 1 s, 256 MB.

## Problem

On an $n \times m$ grid ($n, m \le 1000$, entries with $|a| \le 10^4$), a token starts at $(1, 1)$ and must reach $(n, m)$, moving one cell at a time right, up or down — never left — and never revisiting a cell. Maximise the sum of the entries on the visited cells (the maximum can be negative; a path must still be taken).

Samples: a $3 \times 4$ grid gives 9; an all-negative $2 \times 5$ grid gives $-10$.

## Answer

Because the token never moves left, its intersection with each column is a single **monotone vertical run**: it enters the column from the left at some row and leaves it (or ends) at another row, moving only down or only up in between. Column DP with two states per cell: $dp_0[i]$ = best sum of a partial path whose run in the current column is traversed downwards and ends at $(i, j)$; $dp_1[i]$ = the same with an upward run. Entering the new column from either state of the previous column, then continuing the run within the column, gives the transitions; column 1 is seeded with the downward prefix sums from $(1, 1)$. The answer is $\max(dp_0[n], dp_1[n])$ in the last column. $O(nm)$ time and $O(n)$ memory, in `int64` (a path can hold $10^6$ cells of $10^4$).

Verification: both samples reproduce; 150 random small grids matched exhaustive DFS enumeration of all legal paths.

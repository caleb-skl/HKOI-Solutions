# NP1723 隊列 (Phalanx)

Source: CSP-JS-and-NOIP group, NP1723. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1723 — file I/O: `phalanx.in` / `phalanx.out`. Limits: 1 s, 256 MB.

## Problem

Students stand in an $n \times m$ grid, numbered row-major: cell $(i, j)$ holds student $(i-1)m + j$. Each of $q$ events names a cell $(x, y)$: the student there leaves; row $x$ shifts left to fill the gap (the vacancy ends at $(x, m)$); the last column shifts up (the vacancy ends at $(n, m)$); the departed student returns into $(n, m)$. Output, for each event, the number of the student who leaves. $n, m, q \le 3 \times 10^5$.

Sample ($2 \times 2$, events $(1,1), (2,2), (1,2)$): outputs 1, 1, 4.

## Answer

Model each row without its last cell, and the last column, as a sequence supporting *erase at position* and *push back*. An event $(x, y)$ with $y < m$ takes the leaver from row $x$ at position $y$, moves the last column's $x$-th element into row $x$'s end, and appends the leaver to the last column; an event with $y = m$ simply rotates the last column at position $x$. Each sequence is an implicit treap whose nodes hold **whole runs** of the initial arrangement (a row starts as one run $a, a+1, \dots$; the last column as one run $m, 2m, \dots, nm$), so a row is created in $O(1)$ however wide it is, and every operation is $O(\log)$ expected. Rows are created lazily, only when an event touches them.

Verification: the sample reproduces; 300 random small grids matched a naive simulation of the shifts; a full-size instance ($n = m = q = 3 \times 10^5$) runs in about a second.

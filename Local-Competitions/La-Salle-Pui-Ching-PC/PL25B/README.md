# PL25B Broken Joy-Con

Source: La-Salle-Pui-Ching-PC group, PL25B. (The problem statement is © the organiser, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PL25B — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

On an $R \times C$ grid ($R, C \le 10^9$) Ben starts at $(1,1)$ facing east and can only step east. There are $K \le 3 \times 10^4$ pairs of linked portals; stepping onto a portal instantly teleports him to its partner (arriving by teleport does not re-trigger that portal), and stepping off the grid ends the run in failure. No portal sits on the start or the finish $(R, C)$. Print `YES` iff he reaches the finish.

Samples: the figure instance (portals $(1,3)$–$(3,2)$, $(3,3)$–$(4,2)$, plus an unused pair) → `YES`; portals only in row 2 of a $2 \times 5$ grid → `NO`.

## Answer

The walk is deterministic, so simulate it at the level of events, not cells. The state is the cell Ben is on just after a teleport (or the start). From a state $(r, c)$: the next event is the first portal in row $r$ with column $> c$ (binary search in the row's sorted portal list — the input arrives sorted by row then column). If there is none, he walks east forever: `YES` iff $r = R$ (he reaches $(R, C)$), else `NO` (wall). If there is one, he steps onto it and teleports to its partner — the next state. At most $2K + 1$ states exist, so a repeated state means an infinite loop: `NO`. $O(K \log K)$.

Verification: both samples reproduce; 400 random small grids ($R, C \le 6$, up to 4 portal pairs, including same-row pairs that loop) agreed with a cell-by-cell simulation with loop detection.

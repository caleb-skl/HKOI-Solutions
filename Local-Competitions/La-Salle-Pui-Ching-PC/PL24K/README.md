# PL24K Koala Harris VS Donald Trunk

Source: La-Salle-Pui-Ching-PC group, PL24K. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL24K — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

$N$ states ($2 \le N \le 500$); state $i$ carries $E_i$ electoral votes and popular votes $K_i$ (Koala) and $T_i$ (Trunk). Each state is winner-takes-all; the candidate with more electoral votes overall wins. There are no ties in any state or in the final count (guaranteed). Output `Koala` or `Trunk`.

Sample: electoral totals Trunk 20, Koala 10 → `Trunk`.

## Answer

Sum $E_i$ over the states each candidate wins and compare. $O(N)$.

Verification: the sample reproduces, including the printed per-state breakdown.

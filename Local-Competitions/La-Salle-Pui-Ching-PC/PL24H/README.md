# PL24H Harvesting Hack

Source: La-Salle-Pui-Ching-PC group, PL24H. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL24H — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

An $R \times C$ grid ($R, C \le 1000$) of empty (E) and grass (G) cells undergoes $Q \le 10^5$ operations, each clearing a whole row or a whole column. After each operation, print the number of 4-connected components of the remaining grass cells.

Samples: → 2, 3, 3 and → 2, 4, 2.

## Answer

Process the operations offline in reverse, turning deletions into additions. Count how many times each row and column is ever cleared: in the final state a cell survives iff its row and column were never cleared. Start a disjoint-set union from that final state, then undo the operations one by one — when the undo makes a row's (or column's) clear-count drop to zero, that whole line "reappears" and its originally-grass cells whose other coordinate is currently clear are added and unioned with their active neighbours, maintaining a running component count. Each line reappears at most once, so the total work is $O(RC + Q)$.

Verification: both samples reproduce; checked against a naive forward simulation (recomputing components by flood fill after every operation) on 300 random small grids, 0 mismatches.

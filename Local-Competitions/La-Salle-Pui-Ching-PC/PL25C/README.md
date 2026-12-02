# PL25C Copper Mining

Source: La-Salle-Pui-Ching-PC group, PL25C. (The problem statement is © the organiser, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PL25C — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

An $N \times N$ grid ($N \le 500$) contains exactly 3 copper cells (`X`); the rest are stone. Mine (mark `*`) a minimum number of stone cells so that the three copper cells become connected through copper + mined cells under 4-directional adjacency, and output the resulting grid. Any optimal grid is accepted. (Several sentences of the judge page are truncated as rendered; the meaning is fixed by the samples.)

Samples: the three samples need 3, 2 and 0 mined cells respectively.

## Answer

This is the 3-terminal Steiner tree problem on an unweighted grid, which has the median formula: the minimum tree has $\min_v \sum_i d(v, t_i)$ edges, where $d$ is Manhattan distance and $v$ ranges over all cells. The lower bound holds because any connected set containing the terminals has a branch point $v$ (possibly a terminal) whose three arms give at least $\sum_i d(v, t_i)$ edges; it is attained by taking shortest paths from an optimal $v$ to the three terminals (overlaps between the paths only shrink the union, and the lower bound rules out shrinking below the optimum). So: pick the best $v$, walk a Manhattan shortest path to each terminal (rows first, then columns), and mark the stone cells on the way.

Verification: all three samples attain the proven minimum; 150 random small grids ($N \le 6$) matched an exact Dreyfus–Wagner Steiner DP on cell count, connectivity and copper preservation.

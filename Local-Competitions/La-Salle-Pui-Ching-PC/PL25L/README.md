# PL25L Linesweeper

Source: La-Salle-Pui-Ching-PC group, PL25L. (The problem statement is © the organiser, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PL25L — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

A one-dimensional Minesweeper row of $N \le 10^5$ cells is given as a string over `0`, `1`, `2`, `?`. An opened cell shows the number of mines in its (at most two) adjacent cells, and opened cells are themselves mine-free. The board is guaranteed consistent. Count the unopened cells that contain no mine in **every** mine placement consistent with the numbers — the cells guaranteed safe.

Samples: `?1?` → 0; `0??2?1?` → 2 (cells 2 and 7); `?11?` → 0 (both unopened cells are forced mines).

## Answer

Pad the row with a mine-free sentinel cell at each end so every real digit cell has two neighbours. Run a forward and a backward DP over states $(\text{mine}[i-1], \text{mine}[i])$: a digit cell forces its own mine value to 0 and, once $\text{mine}[i+1]$ is chosen, requires $\text{mine}[i-1] + \text{mine}[i+1]$ to equal the digit. An unopened cell $j$ can hold a mine in some consistent placement iff a forward state and a backward state meet at $\text{mine}[j] = 1$; the answer counts the unopened cells where they cannot meet. $O(N)$ time.

Verification: all three samples reproduce; 600 random small boards (generated from random mine placements with a random subset of safe cells revealed) matched brute-force enumeration of all consistent placements.

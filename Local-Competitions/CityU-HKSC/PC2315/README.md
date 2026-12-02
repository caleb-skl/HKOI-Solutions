# PC2315 Slimes vs Iron Golem

Source: CityU-HKSC group, PC2315. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2315 — standard I/O. Limits: 1 s, 512 MB.

## Problem

On an $R \times C$ arena ($R, C \le 1000$) with at most one obstacle cell, a slime starts at $(1,1)$ and must move to an adjacent non-obstacle cell every second for exactly $S \le 10^4$ seconds, never returning to the cell it came from in the previous second (no 180° turns), ending at the golem's cell. Output any valid move string, or `NO`.

Samples: e.g. $2 \times 2$, $S = 5$, golem $(1,2)$ → `RDLUR`; and a $2 \times 2$ case where the golem cell is itself a dead end, still a win at exactly $S$ (the statement's stated exception).

## Answer

Small grids ($R \cdot C \le 30$) are solved exactly by DP over (time, state), a state being (cell, incoming direction). Otherwise, run forward and reverse BFS over the state graph giving $\mathrm{dist}_0(s)$ and $\mathrm{dist}_T(s)$ for every state. Any length-$S$ walk passes through a state $s$ with $\mathrm{dist}_0(s) + \mathrm{dist}_T(s) \le S$; if equality holds, the two shortest legs already form a valid walk. Otherwise pad the slack at a state carrying a 4-cycle — for each incoming direction there are two unit squares whose traversal ends with that direction, an $O(1)$ check — repeating it $\text{slack}/4$ times; when the slack is $2 \pmod 4$, one 6-cycle (found by local DFS) or one 3-step detour replacing a straight step supplies the extra 2. The constructed walk is simulated before being printed.

Verification: all five samples reproduce (sample 4's walk differs from the printed one but is valid); the exact DP and the constructive path agree with a Python exact DP on 300 random small grids and 400 random medium grids (31–64 cells), covering both YES walks (validated move by move) and NO answers.

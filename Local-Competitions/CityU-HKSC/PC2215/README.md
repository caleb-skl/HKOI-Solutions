# PC2215 Jordon and Simple Maze

Source: CityU-HKSC group, PC2215. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2215 — standard I/O. Limits: 1 s, 256 MB.

## Problem

An $R \times C$ grid ($R, C \le 200$) of uppercase letters, no obstacles. From $(1,1)$ reach $(R, C)$: walk 4-directionally at 1 second per step, or teleport at 0 seconds to any cell with the same letter as the cell you are on, at most $K$ times ($K \le 1000$). Minimise the time.

**Reading.** The page's wording — "the same letter as the one he was originally on" — is ambiguous between the starting cell's letter and the current cell's letter; the sample does not distinguish (its optimal teleport is made from the start cell). The query implements the standard current-cell reading.

Sample: the 4×6 cyclic-letter grid with $K = 1$ → 2 (teleport within 'A' to (4,4), then walk 2 steps).

## Answer

0-1 BFS over (cell, teleports used). Two observations cap the state space: a teleport preserves your letter and reaches its whole class, so consecutive teleports are useless; and each letter can serve as a teleport source at most once in an optimal path (repeating it reaches the same cells with more teleports spent and no less time), so at most 26 teleports ever help regardless of $K$. Each (letter, $k$) class is expanded at most once.

Verification: the sample reproduces; 40 random small grids ($K \le 4$, 3 letters) match a naive state-space Dijkstra with per-cell teleport edges and no caps.

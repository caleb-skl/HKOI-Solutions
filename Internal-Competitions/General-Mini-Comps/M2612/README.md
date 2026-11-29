
# M2612 Grid Blockers

Source: [HKOI Online Judge — M2612](https://judge.hkoi.org/task/M2612) · Time limit: 2.000 s · Memory limit: 256 MB

## Problem

On an infinite 2-D grid, players 1..N move only right (+x) and players N+1..N+M move only up (+y). Player i starts on a distinct cell (Xi, Yi) and writes its number there. The players then take turns cyclically in the order 1, 2, …, N+M, 1, …: on its turn a player tries to step into the adjacent cell in its direction; if the cell is empty it moves there and writes its number there permanently, and if the cell already contains a number the player stops forever on its current cell. The process runs until every player has either stopped or moves forever. Answer Q queries: which number is written in a given cell, or 0 if it stays empty?

## Input

The first line contains N, M and Q. Each of the next N+M lines contains Xi and Yi for player i. Each of the next Q lines contains a queried cell Aj, Bj.

## Output

For each query, one line with the number written in that cell, or 0.

## Samples

Input:
```
1 1 6
1 2
3 1
3 2
4 2
2 2
1 2
3 1
3 4
```
Output:
```
2
0
1
1
2
2
```

Input:
```
5 0 4
3 1
11 1
14 1
7 1
19 1
2 1
3 3
6 1
99 1
```
Output:
```
0
0
1
5
```

Input:
```
2 3 8
1 7
2 5
4 4
5 2
8 1
2 7
3 6
4 6
5 6
6 5
8 7
8 8
9 7
```
Output:
```
1
0
3
4
0
5
5
0
```

## Constraints

0 ≤ N, M ≤ 2×10^5; 1 ≤ Q ≤ 2×10^5; 0 ≤ Xi, Yi ≤ 10^9; 0 ≤ Aj, Bj ≤ 10^9; all starting cells are distinct.

Subtasks: (1) 13 pts, N, M, Q ≤ 20 and all coordinates ≤ 20; (2) 21 pts, N, M, Q ≤ 50; (3) 18 pts, M = 0 and all right-movers share one row; (4) 24 pts, N, M, Q ≤ 10^5 and the starts are strictly monotone in both coordinates; (5) 16 pts, N, M, Q ≤ 10^5 and all Xi are distinct and all Yi are distinct; (6) 8 pts, no additional constraints.

## Answer

[solution.py](solution.py) — A right-mover and an up-mover whose paths cross contest one cell: writing s = X + Y for each start, the up-mover's trail blocks the right-mover exactly when the up-mover has the larger s and its trail actually reaches the crossing row (equal s is won by the right-mover, which acts earlier in each round). A player's stop position therefore depends only on players with larger (or equal) s, so stops are computed in decreasing s order — right-movers before up-movers at equal s — together with the time-0 caps from the next player ahead in the same row or column. Queries are then answered from the per-row and per-column trail intervals. Verified on all three samples and against a literal round-by-round simulation on 250 random small instances (every cell of an 8×8 board compared). Note the worst case is quadratic in the number of crossing pairs, so this is a reference implementation rather than the intended sweep-line solution.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M2511 Move Pads III

Source: [HKOI Online Judge — M2511](https://judge.hkoi.org/task/M2511) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

An N×M grid wraps around (the row below row N is row 1; the column right of column M is column 1). Every cell is lava unless you place a Move Pad on it before the game. A pad points U, D, L or R; a player standing on a pad moves one cell in its direction (wrapping around). The player spawns at (r1, c1) and follows the pads; stepping on a cell without a pad loses immediately. The flag sits at (r2, c2) (which therefore needs a pad) and is collected only if the player arrives there in exactly K steps — arriving earlier is allowed, the game simply continues. Decide whether collection is possible, and if so output any valid pad placement.

Scoring per test case: 100% for a correct Yes/No with a valid construction, 40% for a correct Yes/No with an invalid construction, else 0. A subtask scores the minimum over its test cases.

## Input

First line: N M. Second line: r1 c1 r2 c2 K.

## Output

`No`, or `Yes` followed by N lines of M characters: `.` for lava, or the pad direction `U`/`D`/`L`/`R`.

## Samples

Input:
```
3 3
2 1 2 3 5
```
Output:
```
Yes
...
RRR
...
```
(The walk is (2,1) → (2,2) → (2,3) → (2,1) → (2,2) → (2,3): the flag is reached at step 5.)

Input:
```
3 3
2 1 3 1 999
```
Output:
```
Yes
...
D..
U..
```

Input:
```
4 4
2 1 2 3 1
```
Output:
```
No
```

## Constraints

3 ≤ N, M ≤ 1000; 1 ≤ K ≤ 10^18. Subtasks: (1) 6 pts, K = 1 and the start is interior; (2) 10 pts, N, M ≤ 8, K ≤ 10^9; (3) 18 pts, N = M = 100, K > 10^8; (4) 24 pts, N = M = 100; (5) 20 pts, N = 100, K > 10^8; (6) 22 pts, N = 100.

## Answer

[solution.py](solution.py) — A pad placement makes the walk deterministic, so the walk is a simple path that eventually cycles. The archived construction uses a monotone path from start to flag whose vertical length dv and horizontal length dh are chosen from the wrap classes {dr, N − dr} and {dc, M − dc} (dr, dc the straight distances; a full loop of N vertical steps, resp. M horizontal steps, is also allowed when the other axis moves, realised by interleaving the last step after the other axis). Any such class minimum d = dv + dh with d ≤ K and K − d even works: the flag's pad points back to the previous path cell, forming a 2-cycle, so the flag is reached at steps d, d + 2, d + 4, …. Conversely every path length lies in these classes, so if no class minimum fits, the answer is No. When start equals flag: even K uses a 2-cycle with a neighbour; odd K needs the flag on an odd cycle whose length ℓ divides K — a row cycle with rectangular detours realises every odd length from M up to M + 2⌊M/2⌋(N−1) when M is odd (symmetrically for columns), and the solution searches the divisors of K for a realisable ℓ. Verified against an exhaustive consistent-walk search on all start/flag pairs of the 3×3, 3×4 and 4×4 tori for K ≤ 8 (3,336 cases, including simulation of every Yes construction).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*

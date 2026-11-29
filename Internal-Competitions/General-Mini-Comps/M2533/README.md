# M2533 Hidden Boxes

Source: [HKOI Online Judge — M2533](https://judge.hkoi.org/task/M2533) · Time limit: 1.000 s · Memory limit: 256 MB · C++20 only (function task)

## Problem

An H×W field holds stacks of boxes, one stack per column. Dropping a box on column c raises that stack by 1; whenever a complete horizontal row forms, it clears — every stack drops by the number of cleared rows (equivalently, all heights drop by the minimum height). Dropping onto a full column loses immediately. The field starts non-empty, with no complete row and no box in the top row.

In hidden mode you cannot see the field. Implement

```cpp
void play(int H, int W)
```

using the callbacks `void drop(int c)` (unlimited calls) and `int height()` (returns the current maximum column height, 0 once the field is cleared; at most 4096 calls per game). play is called at most 100 times (once per game); return once the field is clear. Let K be the maximum number of height() calls over all games: a game set scores 0 if the program does not win; otherwise subtask 3 scores 80 if K ≤ 72, 53 + 1.5×(90 − K) if 72 < K ≤ 90, 120 ÷ (log2 K − 4) if 90 < K ≤ 4096, and 0 if K > 4096 (subtasks 1–2 score 10 if K ≤ 256, else 0).

(The page also served a different function task on its first loads — a visible field where solve() moves given boxes onto target cells with drop/shift operations, scored by the number of commands; it is not archived beyond this note.)

## Constraints

In the judged games H = 256 and W = 16; initial heights satisfy 0 ≤ A[i] ≤ H − 1, with at least one 0 and at least one positive entry. Subtasks: (1) 10 pts, all A[i] ≤ 1; (2) 10 pts, A non-decreasing; (3) 80 pts, no additional constraints, partial scoring as above.

## Samples (sample grader)

Input:
```
6 4
1 2 0 2
```
Output: `Accepted: 1` (for the page's example strategy: drop(2) completes and clears the bottom row leaving [0, 1, 0, 1], one height() call shows 1, then drops on columns 0 and 2 clear the field.)

Input:
```
256 16
1 0 1 0 0 0 0 1 0 0 0 0 0 1 1 0
```
Output: `Accepted: 256` (subtasks 1 and 3).

Input:
```
256 16
0 6 8 9 24 25 26 74 106 114 116 149 167 171 186 188
```
Output: `Accepted: 256` (subtasks 2 and 3).

Input:
```
256 16
131 68 39 171 212 0 229 64 236 93 29 214 243 255 46 224
```
Output: `Accepted: 4096` (subtask 3 only). The printed numbers are the page's example strategies' call counts, not requirements.

## Answer

[solution.cpp](solution.cpp) — Measure every column exactly using only the maximum. While another column is empty, dropping into column c never triggers a clear, so the maximum stays put until c itself rises above it — the moment height() exceeds the previous maximum, c's height is that new maximum. The unique empty column is the exception: dropping into it completes a row, everything drops by 1, and the maximum falls instead, which identifies it. If the initial maximum is within W of H, the field is first lowered (dropping into every empty column, then the known one, clears exactly one row per round) so no column can overflow while measuring. With all heights known, raise every non-empty column to the maximum, then drop into the empty column that many times: each drop clears one row and the last empties the field. A `#ifdef LOCAL_TEST` mock grader (reads H W and the initial heights, prints Accepted: <height calls>) verifies the strategy: all four samples are accepted with 13, 132, 1573 and 1708 calls, and 180 random fields (including adversarial ones with maximum 255) are all cleared within the 4096-call cap.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*

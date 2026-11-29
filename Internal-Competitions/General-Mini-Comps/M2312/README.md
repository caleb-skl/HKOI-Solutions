# M2312 Move Pads II

Source: [HKOI Online Judge — M2312](https://judge.hkoi.org/task/M2312) · Time limit: 1.000 s · Memory limit: 256 MB · Sequel to J232 (Move Pads)

## Problem

On an infinite grid (coordinates (x, y); U = (−1, 0), D = (+1, 0), L = (0, −1), R = (0, +1)) all cells start as Stone Floors. The player starts at (R_s, C_s) and performs a Move Instruction Sequence S of length N (characters U, D, L, R), one instruction per departure from a Stone Floor: he steps in the instruction's direction; whenever he enters an Ice Floor (#) he keeps his direction, whenever he enters a Move Pad (U, D, L, R) he turns to the pad's direction, and the instruction ends when he enters a Stone Floor. There are Q events with strictly increasing times T_i:

- `1 T x y d` — immediately after the player takes the T-th instruction (before he reaches the next cell), the Stone cell (x, y) becomes an Ice Floor (d = #) or a Move Pad (d ∈ {U, D, L, R}). The change can affect the T-th instruction's own slide.
- `2 T` — report the player's position after the T-th instruction, or −1 if the T-th instruction is never performed or never terminates.

## Input

First line: N R_s C_s. Second line: the string S. Third line: Q. Then Q lines: `1 T x y d` or `2 T`.

## Output

For each type-2 event, in order: `x y`, or `-1`.

## Samples

Input:
```
6 0 0
URRLLD
5
2 2
1 3 -1 1 U
2 4
1 5 -2 0 #
2 6
```
Output:
```
-1 1
-2 1
-1 -1
```
(In instruction 3 the cell (−1, 1) becomes an upward pad just after the player leaves it, so he stops at (−1, 2); in instruction 4 that pad redirects him to (−2, 1); in instruction 5 the cell (−2, 0) becomes ice just in time for him to slide through to (−2, −1).)

Input:
```
9 0 0
RRRRRRRRR
5
1 1 0 4 D
1 2 1 4 U
2 3
2 4
2 5
```
Output:
```
0 3
-1
-1
```
(In instruction 4 the pads at (0, 4) and (1, 4) bounce the player forever.)

## Constraints

1 ≤ N ≤ 10^6; 1 ≤ Q ≤ 2×10^5; event times strictly increasing within 1..N; −10^9 ≤ R_s, C_s, x_i, y_i ≤ 10^9; a type-1 event's cell is a Stone Floor at that moment. Subtasks: N, Q ≤ 1000 with small coordinates (15 pts); N, Q ≤ 1000 (25 pts); all changes are to ice (20 pts); full (40 pts).

## Answer

[solution.cpp](solution.cpp) — One forward simulation (event times increase). A slide is a walk on the functional graph of states (non-Stone cell, travel direction), each state exiting to one Stone cell or looping; results are memoised, every walked state is registered under its exit cell, and when a cell changes — each cell changes at most once, from Stone — exactly the states that used to exit there are invalidated. Loops are permanent, since a loop uses only non-Stone cells, which never change again. Verified on both samples and against a naive step-by-step simulator on random instances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

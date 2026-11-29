# M2522 Two Circular Shifts

Source: [HKOI Online Judge — M2522](https://judge.hkoi.org/task/M2522) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a permutation A of 1…N, a left circular shift picks a segment [l, r] and moves its first element to the end of the segment. Perform at most two such shifts to minimise the number of inversions of the resulting permutation, and output that minimum.

(This page also served a function-task variant on its first loads — implement `solve(int N, vector<int> A)` in shift.cpp, calling a provided `shift(int x, int y)` — which could not be re-observed afterwards; the plain input/output variant above was served consistently on later loads and is what is archived.)

## Input

First line: N. Second line: the permutation A_1 … A_N.

## Output

A single integer: the minimum achievable inversion count.

## Samples

Input:
```
8
5 1 2 3 4 8 7 6
```
Output:
```
1
```
(Shift [5, 1, 2, 3, 4] to get 1 2 3 4 5 8 7 6, then shift [8, 7, 6] to get 1 2 3 4 5 7 6 8, which has 1 inversion.)

## Constraints

1 ≤ N ≤ 1000; A is a permutation of 1…N. Subtasks: (1) 21 pts, A_1 = N, A_2 = N−1; (2) 8 pts, A_1 = N, N ≤ 80; (3) 12 pts, A_1 = N, N ≤ 200; (4) 14 pts, A_1 = N; (5) 18 pts, N ≤ 200; (6) 27 pts, no additional constraints. A hidden subtask with 1 ≤ N ≤ 3000 and no marks must also be passed for Accepted.

## Answer

[solution.cpp](solution.cpp) — A shift moves one element rightwards past a block, so the problem is: relocate at most two elements, each only rightwards relative to the elements that never move, minimising inversions. Deleting the two moved elements x, y leaves a fixed base sequence; x (resp. y) may be reinserted at any gap at or after its original gap. Its inversion contribution against the base is a walk over the gaps (passing a base element z changes it by +1 if z > x, −1 if z < x), the pair (x, y) contributes [x > y], [y > x], or 0 depending on the order of their gaps (same gap: order them increasingly), and the base keeps the original inversions not involving x or y. All ordered pairs are tried with an O(N) scan each — O(N^3) overall, a few seconds at N = 1000 in this environment, so it is a reference implementation for the stated limits rather than the hidden N = 3000. Verified on the sample and against brute-force enumeration of all pairs of shifts on 120 random permutations.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*

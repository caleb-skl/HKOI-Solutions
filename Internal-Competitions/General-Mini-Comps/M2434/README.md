# M2434 Colouriguessr

Source: [HKOI Online Judge — M2434](https://judge.hkoi.org/task/M2434) · Time limit: 1.000 s · Memory limit: 256 MB · C++20 only (function task; template zip colourguessr.zip provided). Note: the judge page intermittently served a completely different problem under this ID (guessing a hidden picture cell by cell); the version below is the stable one seen on the later loads, and only it is archived.

## Problem

Implement `int[][] colouring(int N, int M)`, returning an N × M array of integers (each between 0 and 10^9). The colouring is valid if every intersection of the grid can be uniquely located from the colours of the four adjacent buildings with their orientation — equivalently, no two oriented 2 × 2 blocks of the array are equal. With C the number of distinct integers used, the score is 100 if C ≤ 16; 55 + 2 × (32 − C) if 16 < C ≤ 32; 15 + 40 × 32 / C if 32 < C ≤ 256; 5 + 15 × 256 / C if 256 < C ≤ 66049; 0 if C > 66049 or the colouring is invalid.

## Sample grader

Input: one line with N and M. Output: your colouring (N lines), then `Correct. Used C colours, score = S` or `Incorrect` with a reason.

Sample 1 input:
```
4 4
```
One valid output (the page's):
```
0 1 0 2
1 2 1 0
2 0 1 2
0 2 1 0
Correct. Used 3 colours, score = 100.000
```
Sample 2 input `2 3` has a printed 2-colour valid output; sample 3 input `3 3` shows a 5-colour colouring judged `Incorrect. Colours of some 2x2 blocks are repeated` (the blocks at (0,0) and (1,1) coincide).

## Constraints

2 ≤ N, M ≤ 257 (one partial-scoring subtask worth 100 points).

## Answer

[solution.cpp](solution.cpp) — A separable construction: c(i, j) = A_i + 16·B_j, where A and B are a De Bruijn sequence B(16, 2) (a cyclic sequence of length 256 over 16 symbols whose consecutive ordered pairs are all distinct). A 2 × 2 block determines (A_i, A_{i+1}, B_j, B_{j+1}) exactly — the low and high parts never mix — and the pairs determine i and j, so all blocks are distinct. It uses 256 colours (score 20.000 at the maximum size; small grids use only the colours in the used prefix of the sequence and can score 100). Sixteen colours would be information-theoretically tight — a 257 × 257 grid has exactly 16^4 = 65536 blocks — and would require a De Bruijn torus rather than this product form. A `#ifdef LOCAL_TEST` grader validates the colouring and prints the score; verified up to 257 × 257.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

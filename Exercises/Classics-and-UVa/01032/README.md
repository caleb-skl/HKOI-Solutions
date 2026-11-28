# 01032 — The N Queen Problem

Source: https://judge.hkoi.org/task/01032 · Time limit: 4.000 s · Memory limit: 256 MB

## Problem

Place N queens on an N × N chessboard so that no two queens share a row, a column or a diagonal. Any valid placement may be output.

## Input

The input contains a single positive integer N, at most 1000. A solution is guaranteed to exist (so N = 2 and N = 3 do not occur).

## Output

N lines, each containing `c r`: a queen at column c and row r (1-based). Any valid placement is accepted.

## Samples

Sample 1 input:
```
8
```
Sample 1 output:
```
1 2
2 6
3 1
4 7
5 4
6 8
7 3
8 5
```

## Constraints

N is a positive integer, at most 1000, with a solution guaranteed to exist.

## Notes

Backtracking is far too slow at N = 1000, so the archived program uses the classical explicit construction: list the even columns then the odd columns as the row order of the queens, with the standard adjustments when N mod 6 is 2 (in the odd columns, swap 1 and 3 and move 5 to the end) or 3 (move column 2 to the end of the even columns and columns 1, 3 to the end of the odd columns). The construction was verified for every N from 4 to 1000: all rows, columns and both diagonal families distinct. The sample's placement is one of many valid answers and need not be matched.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

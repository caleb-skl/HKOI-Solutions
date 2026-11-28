# 01021 — Left Join

Source: https://judge.hkoi.org/task/01021 · Time limit: 3.000 s · Memory limit: 256 MB

## Problem

Tables X (columns A, B) and Y (columns C, B) are joined by the query `SELECT X.A, X.B, Y.C FROM X LEFT JOIN Y ON X.B = Y.B`: rows are paired exactly when their B values are equal (every combination appears); in addition, every row of X with no matching row of Y is kept once, with column C set to `null`. Rows of Y with no match do not appear. Output the resulting view.

## Input

The first line contains nx and ny (1 ≤ nx, ny ≤ 25000). The next nx lines each contain A and B of a row of X. The next ny lines each contain C and B of a row of Y. All values are integers less than 2^31.

## Output

One line per row of the view: A, B and C separated by a single space, with `null` for a missing C. The rows may be presented in any order. There are at most 250000 rows to be returned.

## Samples

Sample 1 input:
```
4 5
1 2
2 2
3 3
4 4
0 2
1 3
2 3
3 3
4 5
```
Sample 1 output:
```
1 2 0
2 2 0
3 3 1
3 3 2
3 3 3
4 4 null
```

## Constraints

1 ≤ nx, ny ≤ 25000; values are integers less than 2^31; the result has at most 250000 rows.

## Notes

Rows are emitted in X order (and, within one X row, in Y order), matching the statement's result table; any order is accepted. As in 01020, the sample contains C = 0 although the Input section says values are positive.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

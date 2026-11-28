# 01020 — Inner Join

Source: https://judge.hkoi.org/task/01020 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Tables X (columns A, B) and Y (columns C, B) are joined by the query `SELECT X.A, X.B, Y.C FROM X INNER JOIN Y ON X.B = Y.B`: rows are paired exactly when their B values are equal, every combination of related rows appears, and unmatched rows are dropped. Compute the number of rows in the resulting view (without building it).

## Input

The first line contains nx and ny (1 ≤ nx, ny ≤ 25000). The next nx lines each contain A and B of a row of X. The next ny lines each contain C and B of a row of Y. All values are integers less than 2^31.

## Output

One integer: the number of rows in the inner-join view.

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
5
```

## Constraints

1 ≤ nx, ny ≤ 25000; values are integers less than 2^31.

## Notes

The count is the sum over each B value of (rows of X with that B) × (rows of Y with that B). The Input section says all values are positive, but the statement's own Table Y and the sample contain C = 0, so 0 must be accepted.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

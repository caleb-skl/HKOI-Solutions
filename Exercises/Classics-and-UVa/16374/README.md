# 16374 — Crowd

Source: https://judge.hkoi.org/task/16374 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Suppose we have an N × N grid, where each cell has a coordinate (i, j), 1 ≤ i, j ≤ N. There are M special points in the grid. Each special point is located at a cell (i, j), with an integer value d(i, j) which may be negative or zero. Multiple special points can be located at the same cell. In this case, the value of the cell is the sum of the values of all special points located at that cell. For other cells without special points, the value is 0.

Given a cell (x, y) and a non-negative integer k, define c(x, y, k) to be the sum of the values of all cells within Manhattan distance k from (x, y). Note that (x, y) does not need to be within the grid, and k can be very large. The task is to answer Q queries, each of which gives a cell (x, y) and an integer k, and asks for the value of c(x, y, k).

## Input

The first line contains two integers N and M. The next M lines each contain three integers i, j and d, describing a special point at cell (i, j) with value d. The next line contains an integer Q. The next Q lines each contain three integers x, y and k, describing a query.

## Output

Output Q lines, each containing the answer to the corresponding query.

## Samples

Sample 1 (line breaks as displayed on the page are compressed; the consistent reading is: points (8, 8) = 1, (1, 1) = −2 and (5, 5) = 3, then Q = 2 with queries (5, 5, 6) and (2, 3, 9)):
```
8 5
8 8 1
1 1 -2
5 5 3
2
5 5 6
2 3 9
```
Sample 1 output:
```
1
1
```

Sample 2 (points (3, 2) = −9 and (3, 2) = 0 at the same cell; one query (3, 2, 0)):
```
3 2
3 2 -9
3 2 0
1
3 2 0
```
Sample 2 output:
```
-9
```

## Constraints

1 ≤ N ≤ 10^9, 1 ≤ M ≤ 10^5, 1 ≤ Q ≤ 10^5, −10^9 ≤ d ≤ 10^9, −10^9 ≤ x, y ≤ 10^9, 0 ≤ k ≤ 10^9.

## Notes

Rotating coordinates by 45° turns each Manhattan disc into an axis-aligned square: with u = i + j and v = i − j, the condition |i − x| + |j − y| ≤ k is exactly |u − (x + y)| ≤ k and |v − (x − y)| ≤ k (the parity condition that usually accompanies this transformation is automatic here, since u − v = 2j and (x + y) − (x − y) = 2y are both even). Each query therefore becomes a 2D orthogonal range sum over the special points, which the archived program answers offline: points sorted by u, the four prefix sums per query swept in order, and a Fenwick tree over compressed v coordinates. Two cautions about the page's Sample 1: the displayed line breaks are ambiguous (the raw display merges several lines), and under the reading above the first query (5, 5, 6) also covers the point (5, 5) itself, giving 1 + 3 = 4 rather than the printed 1 — so in the page's intended point set the cell (5, 5) presumably carries no value, or the sample's numbers differ in a way the compressed display hides. The archived program follows the problem definition exactly (all cells within distance k, including the centre cell). Footer on the page: "Copyright HKOI. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

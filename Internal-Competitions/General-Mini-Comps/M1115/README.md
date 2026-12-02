# M1115 Battleship

Source: [HKOI Online Judge — M1115](https://judge.hkoi.org/task/M1115) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

On an N×M board, S ships are already placed. Count the distinct placements of one further ship of length K (either orientation, wholly inside the board) that does not touch any existing ship, even at a corner — no cell of the new ship may overlap or be orthogonally or diagonally adjacent to an existing ship's cell.

Input: N M S; then S lines X Y L dir, where (X, Y) is the ship's upper-left cell (X is the row, Y the column), L its length, and dir is V (vertical) or H (horizontal); then the integer K on its own line. (N, M ≤ 1000; S ≤ 1000.)

Sample input:

```
4 4 2
2 1 2 V
1 3 2 H
2
```

Sample output: `4` — the valid length-2 placements are H at (3,3), H at (4,3), V at (3,3) and V at (3,4).

## Answer

[solution.cpp](solution.cpp). Mark every cell within Chebyshev distance 1 of an existing ship cell as blocked; a placement is valid iff none of its cells is blocked. Row/column prefix sums over the blocked grid make each placement check O(1), for O(N·M) overall. For K = 1 the horizontal and vertical placements of a cell coincide and are counted once — the statement does not address this case, and counting each free cell once is the natural reading of "distinct placements". Validated against direct enumeration on 150 random small boards (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M1823 Wet Corridor

Source: [HKOI Online Judge — M1823](https://judge.hkoi.org/task/M1823) · Standard I/O, 1.000 s, 256 MB.

## Problem

A corridor has 2 rows and N columns of wet (W) / dry (D) tiles. Mandy starts with her left foot at (1, 1) and her right foot at (2, 1) and must finish with them at (1, N) and (2, N). Feet move one at a time; each move takes 1 second. The total time is the number of moves plus a drying time: the maximum, over the two shoes, of the number of times that shoe gets wet (both shoes can dry in parallel).

## The printed rules contradict Sample 1 — interpretation used here

Read literally (a foot moves right or diagonally by exactly one column), Sample 1 (rows `WWWWD` / `WWDWD`) would need at least 2(N−1) = 8 moves and a drying time of at least 2, totalling ≥ 10 — but the expected output is 4, and the printed explanation lists exactly three steps: (2, 3), (1, 5), (2, 5). Those steps are jumps that pass only over wet tiles **in the foot's own row** and stop at the first dry tile in that row, and the explanation counts each shoe as wet only from its starting tile. Sample 2 (N = 2, all wet → 4) is consistent with both readings.

The solution therefore implements this reading: a move slides a foot rightwards in its row to the first dry tile, or to column N if there is none; a diagonal move switches row at the next column and then slides the same way in the new row. A shoe gets wet only on tiles it stops on — its start tile, and the final tile if a slide runs out of dry tiles at column N — so each foot's wet count is the same on every path, the two feet are independent, and the "at most 1 column ahead" clause (which the sample path itself violates: the feet end up 2 columns apart mid-walk) is not enforced. The statement's illustrative "wet 3 times" example is unattainable under this reading (a shoe can stop on wet tiles at most twice); it only illustrates the max rule.

## Samples

```
5 / WWWWD / WWDWD -> 4
2 / WW / WW -> 4
```

## Answer

[solution.cpp](solution.cpp) — Per foot, BFS over the dry-tile stops of the two rows (slide within a row to the next stop; diagonal into the other row's first stop at or after the next column) gives its minimum number of moves to reach (home row, N). The answer is moves_L + moves_R + max(wet_L, wet_R). Both samples reproduce exactly, and on 200 random small grids the decoupled computation agrees with a joint state-space BFS over both feet and both wet counts under the same move rules.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

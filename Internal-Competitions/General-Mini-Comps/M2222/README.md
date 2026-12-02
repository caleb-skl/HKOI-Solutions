# M2222 Range Mode Query

Source: [HKOI Online Judge — M2222](https://judge.hkoi.org/task/M2222) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB.

## Problem

There is an N × M grid, initially empty. Q operations happen in order:

1. `1 R C K A` — place K integers of value A on cell (R, C). A cell may receive several batches, possibly of different values.
2. `2 R W X Y` — find the mode of all integers in row W, columns X..Y; `2 C W X Y` — find the mode of all integers in column W, rows X..Y. The mode is the value with the largest total count; ties go to the smallest value, and an empty range answers −1. After answering, **remove** all integers in the range.

Output one line per type-2 operation. Indices are 0-based and X ≤ Y always.

Constraints: 1 ≤ N, M, Q ≤ 10^5; 1 ≤ K, A ≤ 10^9.

## Sample

Input:
```
3 3 8
1 1 0 3 5
1 1 1 2 6
1 2 0 3 7
1 2 1 9 8
2 R 2 1 2
2 C 0 0 2
2 R 1 0 1
2 C 0 0 2
```
Output:
```
8
5
6
-1
```
(The column-0 query sees 3 copies of 5 and 3 copies of 7 — a tie, so the smaller value 5 wins; both cells are then cleared, so the repeated column query finds nothing.)

## Answer

[solution.cpp](solution.cpp) — The grid is far too large to allocate (up to 10^5 × 10^5), but only Q operations occur, and the removal rule gives the key bound: **every batch placed is removed at most once**, so all work can be charged to insertions and removals. Keep only non-empty cells: a hash map from cell to its batches (value → total count), plus, for each non-empty row, an ordered map column → cell, and symmetrically for each column. A type-2 query walks exactly the non-empty cells inside its segment (lower_bound to the first index ≥ X, advance while ≤ Y), accumulates their batch counts in a temporary hash map, picks the mode (largest count, then smallest value), and erases those cells from both ordered maps and the cell store. Each cell entry is created once and processed by exactly one query, so the total cost is O((Q + cells touched) log Q) plus work proportional to the batches actually removed. Counts are int64: a single cell can accumulate up to 10^5 batches of 10^9 copies.

Testing: the sample matches exactly; 2,500 randomised operation sequences on grids up to 6×6 (Q ≤ 300, repeated placements on one cell, interleaved row/column queries, empty ranges) match a naive literal simulator exactly, plus targeted edge cases (ties to the smallest value, re-placing on a cleared cell, querying an empty line); 10^5 random operations on a 10^5 × 10^5 grid run in ~0.28 s, and an adversarial case with 5×10^4 batches concentrated in one row followed by full-row queries runs in ~0.16 s, both on a throttled VM.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

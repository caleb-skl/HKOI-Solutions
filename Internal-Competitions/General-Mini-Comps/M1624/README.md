# M1624 Blendoku

Source: [HKOI Online Judge — M1624](https://judge.hkoi.org/task/M1624) · Standard I/O.

## Problem

An N × M grid contains "." cells (not part of the puzzle), "?" cells to fill and "F" fixed cells. You are given exactly E number tiles for the "?" cells and the values of the F fixed cells; all tile numbers together are distinct integers between 1 and 200. Place the tiles so that in every row and every column, the tile values — ignoring "." cells — form an arithmetic sequence. A solution is guaranteed; output the completed grid with 0 for "." cells. (The printed test tables have N ≤ 16, M ≤ 7, E ≤ 42. Note: the statement text says the four integers N M E F are on the "second line", but both samples put them on the first line, as implemented here.)

## Answer

[solution.cpp](solution.cpp). Backtracking search with constraint propagation: whenever a row or column line contains two known values, the whole line is determined — the common difference must divide evenly over the index gap, and every other cell of the line is forced (its value must be an unused given tile). Propagation runs to a fixpoint after each assignment; branching picks an unassigned cell in a line with the most known cells and tries only values whose implied differences are integral.

Both samples reproduce exactly. Validated on generated puzzles (random shapes and several shapes from the statement's test tables) with an independent checker verifying the arithmetic-sequence property of every line, the exact tile multiset and the fixed cells (0 failures).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

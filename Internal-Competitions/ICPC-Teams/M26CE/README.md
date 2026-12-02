# M26CE Erase The Maximums

Source: [HKOI Online Judge — M26CE](https://judge.hkoi.org/task/M26CE) · Standard I/O · Time limit 1.500 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

An N×N board (1 ≤ N ≤ 1500) holds a permutation of 1..N². There are 2N−1 turns, Alice first. On Alice's turn, take the maximum remaining cell of each remaining row, and erase the whole row containing the largest of those maxima. On Bob's turn, do the same with columns. Output every action in order ("Row x" / "Col x", original 1-based indices).

Sample: `3 / 1 8 4 / 3 2 9 / 7 5 6` → Row 2, Col 2, Row 3, Col 3, Row 1.

## Answer

[solution.cpp](solution.cpp). On a row turn, the largest row-maximum overall is simply the row containing the largest remaining cell, so that row is erased; symmetrically for columns. The whole game is therefore: scan values from N² down to 1, skipping cells whose row or column is already erased; each turn erases the row (Alice) or column (Bob) of the first live cell met. O(N²) time and memory. Verified against a naive turn-by-turn simulation on 300 random boards, and run at N = 1500 in about 0.5 s.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

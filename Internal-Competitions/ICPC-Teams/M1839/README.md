# M1839 No sort, no search

Source: [HKOI Online Judge — M1839](https://judge.hkoi.org/task/M1839) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A stripe of 10⁶ squares, initially blank, supports up to 10⁵ operations: "write X Y" sets square Y to X, and "ask X L R" asks about the non-blank cells in [L, R]: if they are not in non-decreasing order (blanks skipped), answer "No sort, no search"; else "Yes" if X occurs among them, else "No".

Sample: writes 13, 15, 15 then asks give No / Yes; overwriting the middle value with 16 breaks the order, and the last ask gives "No sort, no search".

## Answer

[solution.cpp](solution.cpp). Filled cells live in an ordered map; a range's subsequence is unsorted iff a pair of globally consecutive filled cells inside it descends, so the set of descent positions (left cell of each descending consecutive pair) is maintained incrementally — a query inspects only the first descent at or after L. A value-to-positions map answers existence. All operations are O(log n). Verified on the sample and 120 random operation sequences against a naive simulation.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

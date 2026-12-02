# M1801 Two-cube Calendar

Source: [HKOI Online Judge — M1801](https://judge.hkoi.org/task/M1801) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Two cubes with digits on their faces (repeats allowed); a face showing 6 may be flipped to 9 and vice versa. For each of Q ≤ 100 two-digit queries, answer Yes iff one cube can show the first digit and the other the second.

Samples: the standard calendar cubes answer Yes, Yes, Yes, Yes, No, Yes; all-0 vs all-1 cubes answer No, Yes, Yes, No.

## Answer

[solution.cpp](solution.cpp). A digit is showable on a cube if it (or its 6↔9 partner) is among the faces; a query passes iff the two digits assign to the two cubes in either order.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

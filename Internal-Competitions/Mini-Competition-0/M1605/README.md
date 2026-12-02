# M1605 Valentine Gift Box

Source: [HKOI Online Judge — M1605](https://judge.hkoi.org/task/M1605) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

A grid (≤ 1000×1000) of '#' and '.' contains valid gift boxes: odd-sided rectangles (both sides ≥ 5) whose border and central cross (middle row and column) are '#' and whose interior is otherwise '.'. Boxes do not overlap. Output the largest box's area.

Samples: the worked 5×7 example; an 11×7 box → 77; two boxes 5×7 and 5×5 → 35.

## Answer

[solution.cpp](solution.cpp). For each '#' cell as a candidate centre, the horizontal/vertical '#' runs bound the half-width/half-height; each (a, b) is then tested in O(1) — border rows and columns fully '#' via run lengths, and the four interior quadrants free of '#' via a 2D prefix sum. The interior check is essential: two touching boxes can fake a larger border, but their inner borders land inside the candidate's interior and reject it. Verified against a naive full pattern scan on random box layouts. (How touching boxes are delimited is not specified by the statement; the pattern semantics used here match all samples.)

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

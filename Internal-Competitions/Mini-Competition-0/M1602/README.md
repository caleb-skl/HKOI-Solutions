# M1602 Valentine Roses

Source: [HKOI Online Judge — M1602](https://judge.hkoi.org/task/M1602) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

A 5×5 grid of roses coloured 1, 2, 3 (counts guaranteed 16/8/1) must become the concentric target (1s outside, 2s in the 3×3 ring, 3 in the centre). One step swaps any two roses; find the minimum number of swaps.

Samples: a four-misplacement grid → 2; the target itself → 0.

## Answer

[solution.cpp](solution.cpp). Classify misplaced cells by (current, needed) colour: direct pairs fix two cells per swap; the remainder form 3-cycles costing two swaps each. Verified against a constructive swap simulation on random grids.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M1901 Zero and Heart Model

Source: [HKOI Online Judge — M1901](https://judge.hkoi.org/task/M1901) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

A heart model: triangle ABD with base |AB| = x and height |CD| = y (C the midpoint of AB, CD ⊥ AB), plus two semicircles with diameters AC and BC on the other side of AB. Given x, y (≤ 100), find the total area (tolerance 10⁻⁶).

Samples: `8 6` → 36.5663706144; `99 100` → 6874.4218498646.

## Answer

[solution.cpp](solution.cpp). Area = xy/2 + πx²/16 (the two semicircles have radius x/4). Both samples reproduce to the printed digits.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

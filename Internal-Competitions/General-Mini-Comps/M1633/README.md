# M1633 Area of Rectangles

Source: [HKOI Online Judge — M1633](https://judge.hkoi.org/task/M1633) · Standard I/O.

## Problem

Given N axis-aligned rectangles (1 ≤ N ≤ 10^5), each by opposite corners (lx, ly) and (hx, hy) with coordinates in [0, 10^9], compute the area of their union.

## Answer

[solution.cpp](solution.cpp). Sweep line over x: each rectangle contributes an add event at lx and a remove event at hx over its y-interval. The y coordinates are compressed, and a segment tree over the elementary y-intervals keeps cover counts and the currently covered y-length, so the union area accumulates as covered length × Δx between consecutive event positions. All arithmetic is 64-bit.

Validated against unit-cell enumeration on 200 small random instances (0 mismatches). Sample: rectangles (2,2)–(5,7), (1,3)–(6,5), (4,4)–(8,8) → 31.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

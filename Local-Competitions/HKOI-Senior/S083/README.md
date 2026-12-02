# S083 — Storage Box

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S083). Time limit 2.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Books are non-overlapping rectangles in a box. Book A covers book B if a vertical segment from A's bottom edge to B's top edge exists that does not cross B. Only an uncovered book may be removed. Find the minimum number of books to remove so that book K becomes uncovered, and a valid removal order ("none" if K is already uncovered).

## Answer

`solution.cpp` (C++20). The covering test reduces to: the open x-intervals overlap with positive length and A.y1 ≥ B.y2 (intervening books do not block; touching counts; corner-only contact does not). The books that must be removed are exactly the ancestors of K in this cover DAG — every ancestor must precede the books below it — and a topological order of the ancestor set (coverers first, via Kahn's algorithm) is a valid minimal sequence.

## Verification

Both samples reproduced ("2 / 4 3" and "0 / none"). 150 random small rectangle sets match a BFS over removal states for the minimum count, and every emitted sequence is checked to be legal and to uncover K.

# M223C Controlled Roll

Source: [HKOI Online Judge — M223C](https://judge.hkoi.org/task/M223C) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A die starts in a given orientation (the numbers on the top, bottom, left, right, front and back faces — a permutation of 1..6) and undergoes N rotations (1 ≤ N ≤ 10⁵), each U, D, L or R. A U rotation fixes the left and right faces and cycles top → front → bottom → back → top; an L rotation fixes the front and back faces and cycles top → right → bottom → left → top; D is the reverse of U and R is the reverse of L. Output the final orientation in the same face order.

Sample: start (6, 1, 4, 3, 5, 2), sequence UDL → (4, 3, 1, 6, 5, 2) (U and D cancel, leaving the L rotation).

## Answer

[solution.cpp](solution.cpp). Direct simulation of the four rotations, each a 4-cycle of faces applied with explicit temporaries. Verified on the sample and 200 random starting orientations and rotation sequences against an independent simulation written from the printed definitions.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

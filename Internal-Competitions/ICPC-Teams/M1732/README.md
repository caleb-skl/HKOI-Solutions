# M1732 Mary Goes Around Peter

Source: [HKOI Online Judge — M1732](https://judge.hkoi.org/task/M1732) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Mary walks a simple cycle on a grid, given as a string of N/E/S/W moves of length L ≤ 1000 (guaranteed to form a simple cycle enclosing at least one cell). Peter stands strictly inside and turns to face her, completing exactly one full turn per round. Output whether he turns "clockwise" or "anticlockwise".

Samples: NNEESSWW → clockwise; SWSSEEENNNWW → anticlockwise (the page notes Peter has 3 possible positions there and turns anticlockwise from all of them).

## Answer

[solution.cpp](solution.cpp). Peter's turning direction is the sign of the winding number of the cycle around his cell, which is the same for every interior cell and equals the cycle's orientation. The shoelace signed area of the vertex polygon gives it directly: negative (x east, y north) → clockwise, positive → anticlockwise. Verified on both samples and 120 random simple cycles (rectangles and notched rectangles, both orientations) against the shoelace sign computed independently.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

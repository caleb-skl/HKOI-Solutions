# M223F Flow

Source: [HKOI Online Judge — M223F](https://judge.hkoi.org/task/M223F) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

An N × M grid (1 ≤ N, M ≤ 400) of pipe tiles: elbows L1 {top, right}, L2 {bottom, right}, L3 {left, bottom}, L4 {left, top} and straights I1 (vertical), I2 (horizontal), with openings as shown in the statement's figure. Water enters cell (1, 1) from above and follows the pipe in each cell out of its other opening; you win if it leaves the grid through the bottom of the last row. One operation rotates one cell by 90°. Find the minimum number of rotations to win, or −1 if impossible.

Samples: a 3 × 2 grid → 2 (rotate (2, 1) from I2 to I1 and (3, 1) from L4 to L1); the same grid with (2, 1) = L2 instead → −1.

## Answer

[solution.cpp](solution.cpp). The water's trajectory is deterministic, hence a simple path, so the task is a shortest-path problem over states (cell, heading on entry): a straight pipe on the path must lie along the direction of travel (cost 0 if it already does, else 1), and an elbow must connect the entry side to a perpendicular exit side, costing the cyclic distance between the current and required orientations on the L1–L2–L3–L4 cycle; Dijkstra over the 4NM states, accepting whenever a transition exits through the bottom of row N. The statement does not fix a rotation direction, so a quarter turn in either direction costs 1 (an elbow's reorientation cost is therefore 0, 1 or 2); both samples agree with this reading. Verified on both samples and 150 random tiny grids against enumeration of all orientation assignments with direct flow simulation.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

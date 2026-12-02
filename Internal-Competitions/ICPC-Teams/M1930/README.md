# M1930 Conveyor Belt

Source: [HKOI Online Judge — M1930](https://judge.hkoi.org/task/M1930) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

A 2 × N grid (1 ≤ N ≤ 10⁵). Every cell except (2, N) holds a conveyor section pointing up, down, left or right; some are unset ("?"), and (2, N) is the endpoint E. Set every "?" so that an item starting at (1, 1) and following the belts reaches E — or output "Impossible".

Samples: ">?v / ^<E" → ">>v / ^<E"; "?^?< / >?^E" → Impossible; " ?>>^? / ?>>?E" → "v>>^> / >>>>E".

## Answer

[solution.cpp](solution.cpp). In any valid assignment the item's walk to E is a simple path whose every step leaves a cell through that cell's own direction; conversely, any such path gives a valid assignment (point the path's unset cells along the path, set the rest arbitrarily). So a BFS over cells — leaving cell u toward a neighbour is allowed iff u is "?" or its fixed direction points that way — decides feasibility and yields the path. Verified on the samples and 200 random tiny grids against brute force over all "?" assignments.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

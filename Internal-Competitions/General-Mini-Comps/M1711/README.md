# M1711 Word Puzzle

Source: [HKOI Online Judge — M1711](https://judge.hkoi.org/task/M1711) · Standard I/O, 1.0 s, 256 MB.

## Problem

Given an N×M letter grid and a string S, find all starting positions (i, j) from which S can be read in at least one of the 8 directions (dx, dy ∈ {−1, 0, 1}, not both zero). Output the number of such positions, then each position on its own line, sorted by i then j. Constraints: 1 ≤ N, M ≤ 1000, 1 ≤ |S| ≤ 10, lowercase letters only.

## Sample

```
3 3 / ba / cbb bca cbb -> 4: (1,2) (1,3) (3,2) (3,3)
3 3 / bab / bbb bab bbb -> 8: all cells except the centre
```

(The statement text says positions are printed in the format "(i, j)", but both samples print bare "i j" lines; the samples govern and the solution follows them.)

## Answer

[solution.cpp](solution.cpp) — For each of the 8 directions, walk every line of cells parallel to that direction and run KMP for S along the line, marking the start cell of each match. This is O(N·M) per direction; the naive check-every-direction-from-every-cell approach has an 8×10^8 worst case (uniform grid), too risky for the 1-second limit. Verified against both samples and a brute-force checker on 300 random small grids.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

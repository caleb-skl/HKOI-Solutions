# M0651 Largest Palindromic Square

Source: [HKOI Online Judge — M0651](https://judge.hkoi.org/task/M0651) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Given an N×N block of uppercase letters (1 ≤ N ≤ 200), find a largest "palindromic square" inside it: a square that reads the same from left, right, top and bottom, and also after rotation by a right angle and after reflection. Print its top-left corner (R, C, 1-indexed) and side length L, space-separated; any largest square is accepted.

Sample: the 7×7 Z-bordered grid whose centre 5×5 is ABCBA / BDEDB / CEFEC / BDEDB / ABCBA → `2 3 5`.

## Answer

[solution.cpp](solution.cpp). Dihedral invariance is equivalent to two conditions: every row of the square is a palindrome, and the square equals its own transpose. (The statement's two non-examples have all rows and columns palindromic but fail the transpose condition.) Both are made O(1) per candidate: a prefix table over rows of "segment [c, c+L) is a palindrome", and, for each diagonal offset d = r − c, a 2D prefix sum of transpose mismatches g[u][v] ≠ g[v+d][u−d] (the transpose partner of a cell depends only on d). Side lengths are tried from N down and the first hit is printed. Verified on 110 random grids (including planted dihedral squares) against a brute force that tests every square under all rotations and reflections — the returned square is always genuinely palindromic and of maximum side. The sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M1738 Equation Puzzle

Source: [HKOI Online Judge — M1738](https://judge.hkoi.org/task/M1738) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given 9 number tiles (values 1–30, duplicates possible) and 6 operators, arrange the tiles in a 3×3 grid so that six equations hold: the three rows use operators 1–3 and the three columns use operators 4–6, each equation of the form a op b = c reading across or down (layout per the statement's diagram). Output any valid grid, or "No solution".

Sample: tiles 2 2 3 4 5 6 7 10 11 with operators -/+-/* give the grid 11 6 5 / 4 2 2 / 7 3 10; tiles 1–9 with all '+' give "No solution".

## Answer

[solution.cpp](solution.cpp). Enumerate the distinct permutations of the tile multiset (at most 9!) and test all six equations, checking division in the exact form a = b·c since every value is a positive tile. Verified on both samples and 60 random instances against brute-force existence plus independent grid validation.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

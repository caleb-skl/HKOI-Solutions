# T032 Trishade

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T032). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A triangular arrangement of side n (n ≤ 200) is divided into n² unit triangles, numbered from top to bottom, left to right (row band r holds triangles (r−1)² + 1 … r²; odd positions point up, even positions point down). Select a set S of small triangles such that every corner of the subdivision belongs to exactly one selected triangle — an exact cover of the (n+1)(n+2)/2 corners by triangle corner-triples. Any valid set is accepted; the statement guarantees one exists.

Sample: n = 8 → the 15 triangles 1, 5, 8, 16, 17, 20, 33, 36, 38, 42, 50, 54, 58, 61, 64.

## Answer

The instance is solved directly as an exact cover with Algorithm X (choose the uncovered corner with the fewest available triangles, counts maintained incrementally). Which n admit a cover at all is restrictive: exhaustive search proves none exists for n ∈ {2, 4, 5, 7, 14, 16, 17, 19}, and every n ≤ 200 with n mod 12 ∈ {1, 8, 10, 11} was verified to have one (66 values) — the data fits exactly the pattern "a cover exists iff n mod 12 ∈ {1, 8, 10, 11}". On solvable instances the heuristic walks almost straight to a solution (search nodes ≈ number of triangles + 1), and n = 200 (6,767 triangles) finishes in about 0.1 s.

Validation: the program's output for n = 8 is precisely the sample's set; an independent checker confirmed the outputs for all 66 solvable n ≤ 200 are exact covers (every corner covered exactly once). Nothing was submitted to the judge; solutions are written and tested locally only.

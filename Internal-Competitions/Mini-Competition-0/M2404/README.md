# M2404 Not Lonely

Source: [HKOI Online Judge — M2404](https://judge.hkoi.org/task/M2404) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

K citizens (K ≤ 3×10⁵) walk forever on an N×M torus (N, M ≤ 10⁹), one cell per step in fixed directions U/D/L/R. Two citizens have met if they ever share a cell at an integer time or swap cells during a step. Count the citizens who have met someone (the horizon 10¹⁰⁰ is effectively infinite).

Samples: two 6-citizen examples, both → 4.

## Answer

[solution.cpp](solution.cpp). Same-direction pairs never meet. U vs D pairs meet iff they share a column (same-cell needs 2t ≡ Δx (mod N), swapping needs 2t ≡ Δx−1; one of the two is always solvable), and L vs R iff they share a row. A vertical and a horizontal citizen never swap; they share a cell iff va·xb + vb·yb ≡ va·xa + vb·ya (mod gcd(N, M)), where va = +1 for D, −1 for U and vb = +1 for R, −1 for L — a CRT compatibility checked by hashing that key for each of the four direction combinations. Verified against long-horizon simulation on random small tori; both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# PL21I — Inno Per Gli Sconfitti

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL21I). Time limit 0.500 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

There are N schools (4 ≤ N ≤ 100,000); school i has Aᵢ Likes. Jane can buy additional Likes for her three favourite schools X, Y, Z only. Find the minimum total number of Likes she must buy so that each favourite ends with strictly more Likes than every non-favourite school.

## Answer

`solution.cpp` (C++17). The favourites are independent: if M is the largest Like count among the non-favourite schools, favourite f must reach at least M + 1, costing max(0, M + 1 − A_f); sum over the three favourites.

## Verification

Both samples reproduce (33; 2). Note: the printed explanation of sample 1 says the 11 Likes per school are needed "to beat the 4th place school which has 10 Likes" — that sentence is inconsistent with the answer; the binding constraint is the highest non-favourite (20 Likes), which each favourite at 10 must exceed. The formula was also checked against brute-force search over small boost allocations on 200 random cases.

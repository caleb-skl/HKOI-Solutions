# M1701 Hearts

Source: [HKOI Online Judge — M1701](https://judge.hkoi.org/task/M1701) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Make A mini hearts (one hand each), B small and C large hearts (both hands of one person each), and D extra-large hearts (one hand each from two different people; nobody joins more than one; participants' other hands can make minis). Minimise the number of people. A, B, C, D ≤ 10⁹.

Samples: `3 2 1 0` → 5; `2 0 0 1` → 2.

## Answer

[solution.cpp](solution.cpp). Small/large hearts take B + C whole people; extra-large hearts take 2D people whose 2D spare hands absorb minis; the remaining minis pack two per person: (B + C) + 2D + ⌈max(0, A − 2D)/2⌉. Verified against a feasibility search on small values.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M1522 Gyeolhap

Source: [HKOI Online Judge — M1522](https://judge.hkoi.org/task/M1522) · Standard I/O.

## Problem

Gyeolhap pieces have three attributes (shape, colour, background), each with 3 values — 27 distinct pieces, encoded as 3-letter codes (shape C/T/S, colour R/Y/B, background B/G/W). Three pieces form a Hap if in every attribute they are all equal or pairwise different. Given a target N (0 ≤ N ≤ 12) and a fixed top-left piece, arrange 9 distinct pieces on a 3×3 board containing exactly N Haps (any 3 pieces on the board count, regardless of position), or output −1 if impossible.

## Answer

[solution.cpp](solution.cpp). Pieces are vectors of F_3³, and three distinct pieces form a Hap iff their coordinates sum to 0 mod 3 attribute-wise. The Hap count depends only on the 9-piece set, not the arrangement, and translating every piece by a fixed vector of F_3³ preserves Haps — so one template set per achievable count, translated so its first piece lands on the required corner, solves every instance. Enumerating all C(27, 9) = 4,686,825 nine-piece subsets offline shows the achievable counts are exactly {0, 1, 2, 3, 4, 5, 6, 8, 12}; the templates are hardcoded in the solution. (N = 7, 9, 10, 11 are impossible for every board — sample 2's −1 for N = 7 is one instance of this.)

Verified for all 13 × 27 combinations of (N, corner piece): feasible cases produce boards with the correct corner, 9 distinct pieces and exactly N Haps; infeasible cases return −1. Sample 1 (N = 2, corner CBW) yields a valid 2-Hap board.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

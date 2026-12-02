# M1833 Detective J

Source: [HKOI Online Judge — M1833](https://judge.hkoi.org/task/M1833) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Five families (Chan, Lee, Cheung, Wong, Ho) live in five houses in a row, each family owning one of five pets (rat, cow, tiger, rabbit, dragon). Given M instructions — "X owns a Y" or "X and Y are neighbours" (the family's house adjacent to the house of the family owning that pet) — count the arrangements of families to houses and pets to families satisfying all of them. M can be up to 10⁹, so instructions may repeat.

Samples: four "owns" instructions fixing all pets plus "Chan and dragon are neighbours" → 48; two contradictory "owns" instructions for Chan → 0.

## Answer

[solution.cpp](solution.cpp). There are only 50 distinct instruction types, so the input is deduplicated into a constraint set (streaming read), and the 5! · 5! = 14,400 arrangements are enumerated and checked directly. A neighbour instruction naming a pet the family itself owns is automatically unsatisfiable, as a house is not adjacent to itself. Verified on both samples and 60 random instruction sets against an independent permutation enumeration.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

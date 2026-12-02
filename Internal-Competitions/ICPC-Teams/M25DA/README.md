# M25DA Coin Toss

Source: [HKOI Online Judge — M25DA](https://judge.hkoi.org/task/M25DA) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

An infinite board is tiled with squares of side n. A coin of radius r is tossed uniformly at random. Find the probability that the coin does not touch or cross any tile edge (T ≤ 10⁴ test cases, 1 ≤ n, r ≤ 10⁶; answer within 10⁻⁶).

Sample: (n, r) = (4, 1) → 0.25; (4, 2) → 0.

## Answer

[solution.cpp](solution.cpp). By periodicity the coin's centre is uniform over one tile. The coin avoids every edge iff its centre lies in the concentric square of side n − 2r (distance at least r from each edge), which is possible iff 2r < n. Hence P = ((n − 2r)/n)² if 2r < n, else 0 (touching counts as unsafe but is a measure-zero boundary). Verified on the sample and 200 random cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

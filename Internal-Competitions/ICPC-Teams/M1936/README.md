# M1936 How Bad Is The Typo?

Source: [HKOI Online Judge — M1936](https://judge.hkoi.org/task/M1936) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams). Author: percywtc. From 2019 Mini Competition III.

## Problem

Given two equal-length lowercase strings (length ≤ 200), the typo index is the sum over positions of the distance between the corresponding letters on a QWERTY keyboard "treated as a triangular grid". The statement gives no formula — only the keyboard diagram and the examples dist(w, s) = 1, dist(t, z) = 4, dist(y, j) = 2.

Samples: "qwert"/"qserz" → 5; "submit"/"summit" → 2; "iuoweruisdf"/"isourrhisff" → 13.

## Answer

[solution.cpp](solution.cpp). The staggered rows form a triangular lattice; with axial coordinates (q, r) = (index within row, row), the distance is the axial hex distance (|dq| + |dr| + |dq + dr|) / 2. This metric is a reconstruction from the diagram and examples (the page prints no formula), but it reproduces all three printed examples and all three samples, and it agrees with BFS distances on the lattice embedding (keys at (c + r/2, r√3/2), unit-distance neighbours) on 200 random string pairs.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M1702 Archery

Source: [HKOI Online Judge — M1702](https://judge.hkoi.org/task/M1702) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Ten concentric zones at the origin (10-zone radius 40 mm, each lower zone 40 mm more, 1-zone 400 mm). N ≤ 100 arrows of radius R (1–10 mm) land at (Xi, Yi) (one decimal place). An arrow scores the highest zone value its edge touches; sum the scores.

Samples: 29 and 19.

## Answer

[solution.cpp](solution.cpp). The edge attains every distance in [|d − R|, d + R] from the origin, so the score is set by t = |d − R| against the zone radii (boundary counts to the higher zone). Scaling the one-decimal inputs by 10 makes everything integral, and t ≤ T is tested exactly as d ≤ R + T and d ≥ R − T on squared distances — no floating point. (The statement's diagram draws Arrow 1 above the axis while Sample 2 places it below; the distance, hence the score, is the same.) Verified against a floating-point recomputation on random arrows.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

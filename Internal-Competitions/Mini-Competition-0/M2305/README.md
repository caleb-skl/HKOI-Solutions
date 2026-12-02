# M2305 Cupid's Arrow

Source: [HKOI Online Judge — M2305](https://judge.hkoi.org/task/M2305) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Shoot from any point C so the arrow passes through both A and E (either order), with at most K ∈ {0, 1} specular bounces off the interiors of axis-aligned wall segments (N ≤ 2000; touching an endpoint is a pass-through, not a bounce). Maximise the total flight distance; print `:(` if impossible, `INF` if unbounded, else the maximum (a supremum — it need not be attained) to 10⁻⁶ relative error.

Samples: a walled scene → 8√2 for K = 0 and 50/3 for K = 1; a single blocking wall → `:(`; the same scene plus one more wall → `INF`.

## Answer

[solution.cpp](solution.cpp). For K = 0, C lies on line AE; each side's recession is capped by the nearest wall-interior crossing of the line on that side, and a crossing strictly between A and E kills the shot. For K = 1 the bounce must lie between the two points (a bounce before both would sit on line AE, whose reflection cannot contain both points since the line is slanted): for each ordered pair (P1, P2) and wall w, reflect P2 across w's line to P2*, take B = line(P1, P2*) ∩ w in w's interior, require both segments P1–B and B–P2 clear, and let C recede from P1 up to the nearest crossing on that ray. All four samples reproduce exactly, including the unattained supremum 8√2.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

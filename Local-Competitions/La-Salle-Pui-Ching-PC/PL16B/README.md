# PL16B — Salt Trading

Source: La Salle–Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL16B). Time limit 1.000 s, memory 64 MB. (The problem statement is © La Salle-Pui Ching Programming Challenge.) The group list title "A Sequence of Triangles" is stale; the page title is "Salt Trading" and governs.

## Problem

H$100 is split (in real amounts) among three trading routes with return multipliers a, b, c (positive reals): Arabia→Colonia pays a per unit, Arabia→Babytonia pays b, Colonia→Babytonia pays c. Decide whether a split exists under which **every** trader returns strictly more than H$100.

## Answer

`solution.cpp` (C++20). Route amounts x, y, z must satisfy x > 100/a, y > 100/b, z > 100/c (a zero amount returns 0 and fails, so all three bounds are real). Such a split of 100 exists iff the lower bounds sum to less than 100 — any slack can be padded into any route — i.e. iff **1/a + 1/b + 1/c < 1**, evaluated in long double.

## Verification

Both samples reproduced: (3, 3, 3) gives sum exactly 1 → "No"; (3, 4, 2.95) gives ≈ 0.9223 → "Yes" (the page's own distribution, 34 / 25.543 / 40.457, matches the bound analysis).

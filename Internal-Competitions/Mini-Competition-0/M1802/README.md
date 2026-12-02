# M1802 Origami hearts

Source: [HKOI Online Judge — M1802](https://judge.hkoi.org/task/M1802) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

From a W×H sheet, repeatedly cut the largest rectangle of the heart ratio and fold a heart from it, keeping the single rectangular residue, until the best possible heart has area < T; output the total heart area. W, H, T ≤ 10¹⁴ with W·H ≤ 10¹⁴; the answer is accepted within 10⁻⁶ absolute or relative error, and T is guaranteed to stay at least 10⁻⁶ away from every heart area that arises.

Samples: T = 1, 5×1 → 2.5; T = 2, 6×4 → 13.75.

## The statement's gap — and how the samples close it

The prose never states the heart ratio or the heart's area: the ratio 4:1 appears only as braces in the folding diagram, and the heart area = 5/8 of the 4:1 rectangle is forced by the two samples jointly with the greedy rule (5×1: largest 4:1 piece 4×1 → 5/8·4 = 2.5, residue too small; 6×4: hearts 5.625 + 5.625 + 2.5 = 13.75).

## Answer

[solution.cpp](solution.cpp). The greedy always aligns the rectangle's long side with the piece's long side, leaving one rectangular residue. Both regimes have constant heart area — a ≥ 4b cuts ⌊a/4b⌋ blocks of 4b×b at once; a < 4b shrinks b by a/4 per cut (≤ 3 cuts per cycle, and each cycle at least halves the long side) — so the loop is logarithmic even for 10¹⁴-sized sheets. Verified against an exact Fraction-based unbatched greedy on small sheets.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

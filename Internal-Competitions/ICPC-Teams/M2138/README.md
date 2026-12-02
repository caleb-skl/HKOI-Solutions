# M2138 Ivan Loves Tacoyaki+

Source: [HKOI Online Judge — M2138](https://judge.hkoi.org/task/M2138) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

An N × M pan (1 ≤ N, M ≤ 20) of takoyaki, each showing O (sauce up) or X. One operation picks a takoyaki and flips it and its edge-neighbours. Output any sequence of fewer than 1000 operations that makes every takoyaki O, or print "Don't waste time, just eat it!" if that is impossible.

Samples: 1×2 "XX" → one operation at (1, 1); 1×2 "OX" → impossible; a 7×7 board → 3 operations; a solved 2×2 board → 0; a 4×4 board → 8 operations.

## Answer

[solution.cpp](solution.cpp). This is Lights Out: only the parity of flips per cell matters, so the requirement is a linear system over GF(2) with one variable per cell (≤ 400), solved by Gaussian elimination with bitsets. Any solution uses at most N·M ≤ 400 flips, automatically under the 1000 limit; an inconsistent system means no flip sequence of any length works. Verified on all five samples (outputs simulated) and 200 random tiny boards against exhaustive flip-pattern search.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

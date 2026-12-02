# M1835 Clock Angle

Source: [HKOI Online Judge — M1835](https://judge.hkoi.org/task/M1835) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Given a time "hh:mm:ss" (0 ≤ hh ≤ 23), output the angle in degrees between the hour and minute hands of a 12-hour analogue clock. The hands move continuously; the statement does not specify an output precision (samples show four decimal places), and does not say "smaller angle" in words — the standard reading, used here, is the smaller of the two angles.

Samples: 12:00:00 → 0.0000; 03:00:20 → 88.1667.

## Answer

[solution.cpp](solution.cpp). Hour hand at ((hh mod 12) + mm/60 + ss/3600) × 30°, minute hand at (mm + ss/60) × 6°; output min(|difference|, 360 − |difference|) to 10 decimal places. Verified on both samples and 200 random times against the reference formula.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

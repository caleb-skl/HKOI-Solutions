# M1902 Zero and Scheduling Problem

Source: [HKOI Online Judge — M1902](https://judge.hkoi.org/task/M1902) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0 · Special judge (any longest interval and any permitted activity string are accepted).

## Problem

Two schedules of activities (`HH:MM-HH:MM Activity`, N, M ≤ 10, within 07:00–23:00, sorted and non-overlapping except at endpoints). Find the longest period in 07:00–23:00 when both parties are free (touching endpoints is allowed) and output it with any valid activity string; if no positive-length period exists, output `SAD`.

Samples include a 105-minute gap (18:15–20:00), a SAD case, and a 420-minute tie shown two ways.

## Answer

[solution.cpp](solution.cpp). Only the times matter: merge both schedules' busy intervals and take the longest free gap inside [07:00, 23:00]; print it with a fixed activity ("Chat"). Validated checker-style: outputs are re-parsed and verified for maximal length, non-overlap and format on random schedules.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

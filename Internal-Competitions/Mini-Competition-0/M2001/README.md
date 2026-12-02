# M2001 Corona and WFH

Source: [HKOI Online Judge — M2001](https://judge.hkoi.org/task/M2001) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Given a valid 2020 date as `MON D`, output the date 14 days later in the same format (2020 is a leap year).

Samples: FEB 4 → FEB 18; APR 27 → MAY 11.

## Answer

[solution.cpp](solution.cpp). Add 14 days with month lengths (February = 29), wrapping December into January. Verified against Python's datetime over random 2020 dates.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

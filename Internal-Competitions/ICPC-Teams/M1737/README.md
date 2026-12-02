# M1737 Halloween or Christmas?

Source: [HKOI Online Judge — M1737](https://judge.hkoi.org/task/M1737) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

Convert a date between October and December, where the October day is written in octal and the December day in decimal (the joke being 31 OCT = 25 DEC). Input is one line "OCT XX" or "DEC YY" with a two-digit day; output the converted date with a two-digit day, or "No solution" if the conversion is impossible. Both months have 31 days.

This page serves **two sample variants**. Loads 1–6 showed a variant whose Samples 3–6 and explanations are internally inconsistent (it claims 32 is not a valid octal number, and that 31 is not a valid day in October while still outputting it). Loads 7–10 showed the coherent variant, which this solution implements per the archive policy (live-last, self-consistent): a date is valid when its **written** two-digit day lies in 01–31, and an OCT day must use octal digits only. Under that rule: OCT 31 → DEC 25, DEC 25 → OCT 31, OCT 16 → DEC 14, OCT 18 → No solution (8 is not an octal digit), DEC 27 → No solution (27₁₀ = 33₈, but the written OCT day 33 exceeds 31), OCT 01 → DEC 01.

## Answer

[solution.cpp](solution.cpp). Direct conversion with the written-day validity checks above. Verified on all six live-last samples and on all 200 possible written days against a reference implementation of the same rules.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

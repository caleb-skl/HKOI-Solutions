# M1603 Valentine Kisses

Source: [HKOI Online Judge — M1603](https://judge.hkoi.org/task/M1603) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Count kisses in N ≤ 100 lines of text (each < 100 characters): a kiss is ">" followed by one or more "3"s followed by "<", and contributes the number of "3"s. Output the total over all lines.

Samples: three lines with >3<, >33<, >3< → 4; >333333< and >3333< → 10.

## Answer

[solution.cpp](solution.cpp). A single left-to-right non-overlapping scan per line. (Edge cases like unmatched ">" are not defined by the statement; the scan simply skips them.) Verified against a regex count on random texts.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

# M1830 Lazy Tutor

Source: [HKOI Online Judge — M1830](https://judge.hkoi.org/task/M1830) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

N ≤ 19 true/false questions; M students each given as a 0/1 string of correct answers, and Q queries each a 0/1 string of chosen questions (M, Q ≤ 2^N). A student scores full marks for a query iff they answer every chosen question correctly (the empty query scores everyone). For each query, count the students with full marks.

Sample: students 010, 111, 000, 110 and queries 010, 000, 111 → 3, 4, 1.

## Answer

[solution.cpp](solution.cpp). Students and queries are bitmasks; a student covers a query iff (student & query) == query. Counting students per exact mask and running a SOS DP over supersets gives the covering count for every mask, so each query is answered in O(1). Verified on the sample and 60 random instances against direct counting.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

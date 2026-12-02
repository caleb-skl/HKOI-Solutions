# M1211 Course II

Source: [HKOI Online Judge — M1211](https://judge.hkoi.org/task/M1211) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

N students, M courses and K enrolment records. Input: N M K; then N student names (one per line); then M course names; then K lines "student course". Find the course taken by the most students. Output: the course name, then the number of students who took it, then those students' names, one per line, in alphabetical order. (1 ≤ N, M ≤ 10, 1 ≤ K ≤ 100; names at most 20 characters, distinct within each list. The statement claims the name lists are given in alphabetical order, but its own sample does not — the order of the input lists is irrelevant to this solution.)

Sample: with students George, Vivian, Paul, Peter, John and 12 records, English is taken by all 5 students, so the output is `English`, `5`, then George, John, Paul, Peter, Vivian.

## Answer

[solution.cpp](solution.cpp). Collect the set of students per course (a repeated record for the same student and course counts once), pick the largest set, and print its members sorted. Ties between courses are not resolved by the statement; the first course in input order attaining the maximum is used. Sample reproduces exactly.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

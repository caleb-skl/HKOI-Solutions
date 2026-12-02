# M0912 Users' Preferences

Source: [HKOI Online Judge — M0912](https://judge.hkoi.org/task/M0912) · Standard I/O · Time limit 1.000 s · Memory limit 32 MB.

## Problem

N users each give an integer preference for each of M criteria (input: N M, then N lines of M integers). For each criterion, print its majority preference — the value held by more than half of the users — as one line of M integers separated by spaces. A majority is guaranteed to exist for every criterion. (1 ≤ N, M ≤ 100,000 with N × M ≤ 5,000,000.)

Sample: the 5×4 table in the statement → `1 2 3 1` (each column's majority appears exactly 3 times out of 5).

## Answer

[solution.cpp](solution.cpp). A Boyer–Moore majority-vote pass per column over the stored matrix finds the unique candidate, which the guarantee makes the answer — no counting pass is needed. Verified against exact counting on 50 random tables with planted majorities (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

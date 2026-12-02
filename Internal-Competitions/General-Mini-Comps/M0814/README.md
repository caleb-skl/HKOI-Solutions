# M0814 HKOI Online Contest System

Source: [HKOI Online Judge — M0814](https://judge.hkoi.org/task/M0814) · Standard I/O · Time limit 5.000 s · Memory limit 256 MB.

## Problem

There are N tasks and L submissions. A task's score is 100 if accepted, minus 10 for each failure for that task. Input: N L; then N task names (may contain spaces); then L submission lines, each a task name followed by Fᵢ (the last token), where Fᵢ = 0 means accepted and otherwise Fᵢ is a failure count. Output one line per task in input order: the name left-aligned and the score right-aligned in a two-column style with exactly one space between the columns. (1 ≤ N < L < 10,000; 0 ≤ Fᵢ ≤ 10.)

Sample: tasks Alice's Bookshelf / Learning Statistics / Breaking Metal Chains / HKOI Online Contest System with submissions giving failure totals 0 (accepted), 5 (then accepted), none, and 2 + 3 + 4 = 9 (then accepted) → scores 100, 50, 0, 10, printed as four 30-character lines: the name padded to the longest name (26), one space, the score right-aligned in width 3.

## Answer

[solution.cpp](solution.cpp). Sum each task's Fᵢ over its submissions; the task is accepted iff some submission has Fᵢ = 0, scoring 100 − 10 × (failure total) if accepted and 0 otherwise. Print with the name field as wide as the longest name and the score field as wide as the widest score. Two points the statement leaves open, resolved as follows and flagged here: failures are summed over **all** submissions of the task (the sample's accepted tasks pin the summation — 2 + 3 + 4 = 9 failures → 10 points — but cannot distinguish failures after an acceptance, which this solution counts, following the wording "each failure for that task"), and no floor is applied to the score. The exact column format was verified against the raw sample text (spaces preserved): every sample line is exactly 30 characters. Verified byte-exactly on the sample and against a reference implementation on 100 random instances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

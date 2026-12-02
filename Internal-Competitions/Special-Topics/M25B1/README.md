# M25B1 The Big Prize

Source: [HKOI Online Judge — M25B1](https://judge.hkoi.org/task/M25B1) · Function task (C++20) · Time limit 1.000 s · Memory limit 256 MB · Special Topics (IOI 2017 "prize", CC BY 3.0).

## Problem

There are n boxes (3 ≤ n ≤ 200000); box i holds a prize of type p[i] ∈ [1, v], type 1 (the diamond) occurring exactly once. Type counts grow super-quadratically: if there are k prizes of type t − 1, there are strictly more than k² of type t. Implement `find_best(n)`, which may call `ask(i)` returning {L, R} — the numbers of strictly more expensive prizes to the left and right of box i — and must return the diamond's position. Calling ask more than 10000 times scores 0.

Sample: types 3 2 3 1 3 3 2 3 → return 3.

## Answer

[solution.cpp](solution.cpp). Write s(i) = L + R; s depends only on the box's type, and distinct types give distinct s. If two asked boxes l < r have s(l) = s(r) (same type) and L(l) = L(r), no box between them is more expensive than that type, so the diamond is not inside — find_best recursively subdivides only intervals whose endpoint signatures differ, returning immediately on s = 0 and using s = 1 boxes (type 2) as directional oracles. Because boxes that are not the cheapest type number below ~480 under the growth condition, the recursion stays small: at most 3438 queries over 36 random, clustered and spread test instances (n up to 50000) with a mock grader built to the sample-grader protocol.

---
*Statement summarised from the task page. Copyright IOI 2017 organizer / Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution 3.0 Unported licence.*

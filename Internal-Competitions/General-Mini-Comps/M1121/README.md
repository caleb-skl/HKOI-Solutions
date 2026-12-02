# M1121 Sausage Tasting

Source: [HKOI Online Judge — M1121](https://judge.hkoi.org/task/M1121) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

There are N types of sausage, Q_i of type i. On the k-th day he eats k distinct types of sausage, at most one of each type that day. Type i can therefore be eaten on at most Q_i days in total. Output the maximum number of days he can keep eating. (1 ≤ N ≤ 1000, 1 ≤ Q_i ≤ 2000.)

Sample: `3` / `2 2 2` → `3` (day 1: one type; day 2: two other types; day 3: all three — each type is eaten exactly twice).

## Answer

[solution.cpp](solution.cpp). For a given number of days D, the eating plan is a (0,1)-matrix whose rows are days with sums 1..D and whose columns are types with sums at most Q_i. By the Fulkerson–Chen–Anstee / Gale–Ryser conditions such a matrix exists iff for every s = 1..D the s largest day demands fit the columns: s(2D − s + 1)/2 ≤ Σ_i min(s, Q_i). Feasibility is monotone in D (dropping the last day of a D-day plan gives a (D−1)-day plan), and D ≤ N because day D needs D distinct types, so the answer is found by binary search. Validated against max-flow feasibility checks on 120 random small instances (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

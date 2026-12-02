# M1644 Moliu Queries

Source: [HKOI Online Judge — M1644](https://judge.hkoi.org/task/M1644) · Standard I/O.

## Problem

Given a binary string s of length N (N, Q ≤ 5×10^5), process Q operations: type 1 toggles s[L..R]; type 2 asks for Σ_{L ≤ l ≤ r ≤ R} V(l, r), where V(l, r) is the length of the longest alternating subsequence inside s[l..r].

## Answer

[solution.cpp](solution.cpp). The longest alternating subsequence of a binary string is its number of runs, so with t_i = [s[i] ≠ s[i+1]], V(l, r) = 1 + Σ_{i=l}^{r−1} t_i. A type-2 query becomes

len(len+1)/2 + Σ_{i=L}^{R−1} t_i·(i−L+1)(R−i), where len = R−L+1,

and (i−L+1)(R−i) = −i² + (R+L−1)·i + R(1−L). Three Fenwick trees over the t array maintain Σt, Σt·i and Σt·i², combined in __int128. Toggling s[L..R] flips only the two boundary transitions t_{L−1} and t_R, so updates are O(log N).

Validated against brute force on 150 random small instances (0 mismatches). Sample outputs: 10, 8, 16.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

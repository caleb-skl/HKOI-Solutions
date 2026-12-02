# M1621 Unsorting a Sequence

Source: [HKOI Online Judge — M1621](https://judge.hkoi.org/task/M1621) · Standard I/O.

## Problem

Given a_1..a_N, insert exactly L − N positive integers (each ≤ 10^9) to form a sequence of length L that has a as a subsequence, is NOT sorted in ascending order (not non-decreasing), and is lexicographically smallest among all such sequences. Output "No solution" if impossible. 1 ≤ N ≤ L ≤ 10^5, a_i ≤ 10^9.

## Answer

[solution.cpp](solution.cpp). If a is already not non-decreasing, every insertion stays non-sorted, and the answer is (L − N) ones followed by a. If a is non-decreasing and L = N, there is no solution. Otherwise the answer is built greedily left to right: at each position, try candidate values in increasing order (insert 1, place the next a_i, insert 2, insert a_i + 1) and take the first that leaves the state completable — a descent can still be created iff one of: a placed value > 1 can be followed by an inserted 1; the next a_i is smaller than the last placed value; at least two inserts remain (insert 2 then 1); a later a_j > 1 can be followed by the last insert 1; or an inserted a_i + 1 can be placed just before a_i.

Validated against brute-force enumeration of all insertion sequences on 400 small random cases (0 mismatches). Samples: `1 2 3`, L = 4 → `1 2 1 3`; `7 6 5`, L = 4 → `1 7 6 5`; `10 20 30`, L = 3 → No solution.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

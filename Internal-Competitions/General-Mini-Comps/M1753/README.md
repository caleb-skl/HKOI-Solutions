# M1753 Number of Inversions

Source: [HKOI Online Judge — M1753](https://judge.hkoi.org/task/M1753) · Standard I/O, 3.0 s, 256 MB.

## Problem

Given an array of N elements and Q online changes: change i sets the element at position ((a_i × ans_{i−1} + b_i − 1) mod N) + 1 to c_i, where ans_{i−1} is the inversion count before the change. Output ans_0, …, ans_Q (the inversion count before the first change and after each change). Constraints: N ≤ 10^4, Q ≤ 10^5, a_i, b_i, c_i ≤ 10^9.

## Samples

```
4 2 / 1 2 3 4 / (10 4 1) (10 1 4) -> 0 2 5
5 5 / 3 8 10 6 4 / ... -> 5 6 8 8 8 6
5 5 / 10 1 5 7 9 / ... -> 4 5 2 2 2 2
```

## Answer

[solution.cpp](solution.cpp) — Changing a[pos] from old to new changes the inversion count by #{j < pos : a[j] > new} + #{j > pos : a[j] < new} − #{j < pos : a[j] > old} − #{j > pos : a[j] < old}. These range value-count queries are answered in O(√N) with a sqrt decomposition over positions whose blocks keep sorted values. The initial count uses coordinate compression (all c_i are known from the input, so every value that will ever appear can be compressed offline) plus a Fenwick tree. The position formula is evaluated in __int128 to avoid overflow. Verified against all three samples and 150 random cases against naive recomputation.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

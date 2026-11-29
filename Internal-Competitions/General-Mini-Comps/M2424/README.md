# M2424 Binary Strings

Source: [HKOI Online Judge — M2424](https://judge.hkoi.org/task/M2424) · Time limit: 1.000 s · Memory limit: 256 MB · C++20 only

## Problem

Given a string S of length N over {0, 1, ?} and an integer M, let T be the alternating string of length M starting with 0 (T_i = i mod 2). You may replace some of the `?` characters in S by 0 or 1 (each `?` may also be left as `?`; fixed characters cannot change). First maximise the number of (possibly overlapping) occurrences of T as a substring of the resulting string; call the maximum K. Among all replacements achieving K occurrences, minimise the number of `?`s replaced. Output K on the first line and the minimum number of replacements on the second. (Scoring on the judge: 100% if both lines are correct, 70% if only the first is correct and the second is an integer in [0, N], else 0%.)

## Input

First line: N M. Second line: S.

## Output

Two lines: K, then the minimum number of replacements.

## Samples

Input:
```
5 2
11?0?
```
Output:
```
1
1
```
(Replace only the last `?` by 1, giving 11?01 with one occurrence of T = 01.)

Input:
```
9 3
01??01???
```
Output:
```
4
5
```

## Constraints

1 ≤ N, M ≤ 10^6. Subtasks: (1) 15 pts: no `?` in S; (2) 14 pts: at most 10 `?`s, N, M ≤ 1000; (3) 34 pts: N, M ≤ 5000; (4) 37 pts: no additional constraints.

## Answer

[solution.cpp](solution.cpp) — A start position p can host an occurrence iff no fixed character in [p, p+M) conflicts with T. Two occurrences of the same parity always agree on shared positions, while opposite-parity occurrences conflict iff their windows overlap; hence, in the sorted order of chosen starts, only consecutive starts matter (opposite parity needs distance ≥ M). If the previous chosen start is q, the new window only uncovers `?`s in [max(p, q+M), p+M), so the extra replacement cost depends only on the previous start. A DP over feasible starts with lexicographic objective (max occurrences, then min replacements) and segment-tree transitions over the two parity classes computes both answers in O(N log N). Verified on both samples and against brute force over all replacements on random small strings.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under Creative Commons Attribution-ShareAlike 4.0 International licence.*

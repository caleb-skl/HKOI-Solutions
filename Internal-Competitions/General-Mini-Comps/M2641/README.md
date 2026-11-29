# M2641 Subtree Dictionary

Source: [HKOI Online Judge — M2641](https://judge.hkoi.org/task/M2641) · Time limit: 1.000 s · Memory limit: 1024 MB

## Problem

A rooted tree has N nodes (1..N, rooted at 1); node i carries a non-empty lowercase string Si. Each query j gives a node Xj and a non-empty lowercase string Tj; count the nodes u in the subtree of Xj such that Su occurs at least once as a contiguous substring of Tj. Nodes with equal strings are counted separately; a node counts at most once per query even if its string occurs in Tj many times.

Input is read from the file `dict.in` and output written to `dict.out` (anything printed to standard output is ignored).

## Input

Line 1: N, Q. Line 2: the parents P2 … PN (1 ≤ Pi < i). Next N lines: S1 … SN. Next Q lines: Xj, Tj.

## Output

Q lines, one count per query.

## Samples

Input:
```
5 4
1 1 2 2
a
ab
bc
b
abc
1 abc
2 abc
3 abc
2 b
```
Output:
```
5
3
1
1
```

Input:
```
4 3
1 1 3
a
b
a
c
1 ab
3 a
1 c
```
Output:
```
3
1
1
```

Input:
```
5 4
1 2 3 4
a
aa
aaa
b
aba
1 aaaa
2 aaaa
1 ababa
4 ababa
```
Output:
```
3
2
3
2
```

## Constraints

2 ≤ N ≤ 10^5; 1 ≤ Q ≤ 10^5; Σ|Si| ≤ 5×10^5; Σ|Tj| ≤ 5×10^5; all strings non-empty lowercase. The 20 test cases group as: case 1 small (N, Q ≤ 200, sums ≤ 2000); cases 2–3 with every |Si| = 1; cases 4–5 with sums ≤ 10^4; cases 6–7 with Q ≤ 5000; cases 8–10 with the tree a chain; cases 11–12 where each Si occurs in each Tj at most once; cases 13–20 unrestricted.

## Answer

[solution.cpp](solution.cpp) — Aho–Corasick automaton over the distinct node strings. Each query text is scanned once; the distinct patterns occurring in it are enumerated by following dictionary suffix links, stopping at the first pattern already seen for this query (the seen set is upward-closed along those links, so nothing is missed and each pattern is reported once). An Euler tour turns subtrees into contiguous intervals, each pattern owns the sorted list of its nodes' entry times, and the query answer is a sum of binary-search counts. The program reads `dict.in` / writes `dict.out` when the file is present, and falls back to stdin/stdout otherwise. Verified on all three samples (in both file and stdin modes) and against brute force on 200 random small instances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under a Creative Commons Attribution-ShareAlike 4.0 International licence.*

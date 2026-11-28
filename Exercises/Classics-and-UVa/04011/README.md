# 04011 — Shortest Superstring

Source: https://judge.hkoi.org/task/04011 · Time limit: 2.000 s · Memory limit: 256 MB

## Problem

Given a set S of strings, the degree of a string t is defined as the number of strings in S that appear in t as a contiguous substring. The shortest superstring of S is the shortest string whose degree is at least N, where N is given. If there are multiple such strings, any of them will do. Find the length of the shortest superstring of S.

## Input

The first line contains two positive integers N and M, separated by a single space. The following M lines each contains one string S. Each string is not longer than 100 characters and consists of lowercase and uppercase letters only.

## Output

Output a single integer: the length of the shortest superstring.

## Samples

Sample 1 input:
```
5 7
baaaa
bbbb
abca
cabc
aaaa
bcab
abcabcab
```
Sample 1 output:
```
8
```

## Constraints

1 ≤ N ≤ 100; 1 ≤ M ≤ 100 (an earlier-seen version of the page gave 1 ≤ N ≤ 8, 1 ≤ M ≤ 12).

## Notes

Despite the title, this is not the classical shortest-common-superstring problem: occurrences are counted with multiplicity and with overlap. In the sample, the string "aaaaaaaa" (length 8) contains the pattern "aaaa" at five overlapping positions and no other pattern at all, and that already gives degree 5 = N. The archived program builds an Aho–Corasick automaton of the patterns and breadth-first searches over (automaton node, occurrence count capped at N) for the shortest string whose count reaches N. The judge page alternates between two constraint sets (N ≤ 8, M ≤ 12 on some loads; N ≤ 100, M ≤ 100 on others) with identical statement and sample; the archived program handles the larger one.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

# M2441 String Matching Task Pro Max

Source: [HKOI Online Judge — M2441](https://judge.hkoi.org/task/M2441) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given strings S and T of lowercase letters, process Q operations and after each output the number of (possibly overlapping) occurrences of T as a substring of S. The first output line is the initial count, before any operation. Operations, one per line:

- `1 c` — append character c to S.
- `2 c` — append character c to T.
- `3` — delete the last character of S (S stays non-empty).
- `4` — delete the last character of T (T stays non-empty).

## Input

First line: N M Q. Second line: S. Third line: T. Then Q operation lines.

## Output

Q + 1 lines with the occurrence counts.

## Samples

Input:
```
11 2 13
mississippi
is
1 s
2 s
3
2 i
2 p
3
3
3
4
4
4
4
1 i
```
Output:
```
2
3
2
2
2
1
1
1
0
2
2
2
3
4
```
Samples 2 and 3 are downloadable files (satisfying Additional Properties A and B below).

## Constraints

1 ≤ N, M ≤ 3 × 10^5; 1 ≤ Q ≤ 3 × 10^5 (some cases have Q = 0). 25 test cases with Additional Properties: A: no operation of type 1; B: no operation of type 2; C: no operation of type 3; D: no operation of type 4.

## Answer

[solution.cpp](solution.cpp) — Maintain L[p] = lcp(S[p..], T) for every position p of S; p is an occurrence iff L[p] = |T|. Each operation changes L in a controlled way: appending to T can only extend positions already at L = |T| whose next S character matches; deleting from T caps the top bucket down; appending to or deleting from S only affects "exhausted" positions — those whose whole suffix is a prefix of T, which are exactly the border chain of the longest prefix of T that is a suffix of S — plus the created/removed last position. Positions live in buckets by L value with O(1) moves, and the answer is the size of bucket |T|. The border chain is walked via the prefix function of T (maintained as a stack); the automaton states of S's prefixes are also kept as a stack, rebuilt with one scan after T has changed. Worst-case cost is linear per operation on highly periodic strings (e.g. all 'a's), fast otherwise. Verified on the sample and against naive recounting on random operation sequences over alphabets of size 1, 2 and 3.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*

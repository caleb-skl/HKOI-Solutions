# E3615 — Count Non-overlapping Matches

Source: https://judge.hkoi.org/task/E3615 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A text string and a pattern string are given. Count how many times the pattern occurs in the text as a contiguous substring using non-overlapping matching: after a match, the search continues from immediately after the end of that match; when there is no match at the current position, the search advances by 1. On the judge page the inputs are described as fixed values stored in variables; the archived program reads them from standard input in the order shown in the samples.

## Input

Two lines: the text, then the pattern.

## Output

Print the number of non-overlapping occurrences of the pattern in the text.

## Constraints

- The text has length at most 1000
- The pattern has length at most 100
- Lowercase English letters only

## Samples

### Sample 1

Input:
```
aaaaa
aa
```

Output:
```
2
```

### Sample 2

Input:
```
ababab
aba
```

Output:
```
1
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

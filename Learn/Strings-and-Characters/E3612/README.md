# E3612 — First Character Position

Source: https://judge.hkoi.org/task/E3612 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A string s and a character c are given. Find the position of the first occurrence of c in s and print it. (The page does not state the indexing explicitly; the samples establish 1-based positions.) On the judge page the inputs are described as fixed values stored in variables; the archived program reads them from standard input in the order shown in the samples.

## Input

Two lines: the string s, then the character c.

## Output

Print the 1-based position of the first occurrence of c in s; if c does not occur, print -1.

## Constraints

- The string has length at most 1000
- Lowercase English letters (a-z) only
- c is a single lowercase English letter

## Samples

### Sample 1

Input:
```
banana
a
```

Output:
```
2
```

### Sample 2

Input:
```
hello
x
```

Output:
```
-1
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

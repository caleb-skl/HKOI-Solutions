# E3611 — Contains a Character

Source: https://judge.hkoi.org/task/E3611 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A string s and a character c are given. Find all positions where c occurs in s and print them. (The page does not state the indexing explicitly; the samples establish 1-based positions.) On the judge page the inputs are described as fixed values stored in variables; the archived program reads them from standard input in the order shown in the samples.

## Input

Two lines: the string s, then the character c.

## Output

Print all 1-based positions where c occurs in s, separated by single spaces, in increasing order; if c does not occur, print -1.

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
2 4 6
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

# E3482 — Letter Swap Commands

Source: https://judge.hkoi.org/task/E3482 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read an initial string S and process Q letter-swap commands in input order. Each command gives two different lowercase letters A and B: in the current string, change every A to B and every B to A, leaving other letters unchanged. Both replacements use the string as it was before that command (a letter changed from A to B must not immediately change back); later commands act on the result of earlier commands. Output the string after each command.

## Input

Line 1: the initial string S. Line 2: the integer Q. Then Q lines, each with two letters A and B separated by one space.

## Output

Output Q lines: the current string after each command, even if the command makes no change.

## Constraints

- 1 ≤ |S| ≤ 20, lowercase English letters
- 1 ≤ Q ≤ 100
- A ≠ B in each command

## Samples

### Sample 1

Input:
```
cabba
3
a b
b c
a b
```

Output:
```
cbaab
bcaac
acbbc
```

### Sample 2

Input:
```
moon
3
a z
m n
m n
```

Output:
```
moon
noom
moon
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

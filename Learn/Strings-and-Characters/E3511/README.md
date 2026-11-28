# E3511 — Exact String Match

Source: https://judge.hkoi.org/task/E3511 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Two strings are given (stored in the variables `first` and `second` on the page). Check whether they are exactly identical. Comparison is case-sensitive: the strings are equal only if they have the same length and every character at the same index matches exactly. On the judge page the inputs are described as fixed values stored in variables; the archived program reads them from standard input in the order shown in the samples.

## Input

Two lines: the first string, then the second string.

## Output

Print `YES` if the two strings are exactly identical, `NO` otherwise.

## Constraints

- Each string has length at most 1000
- Printable ASCII characters (codes 32 to 126) only

## Samples

### Sample 1

Input:
```
hello
hello
```

Output:
```
YES
```

### Sample 2

Input:
```
apple
Apple
```

Output:
```
NO
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

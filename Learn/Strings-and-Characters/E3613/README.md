# E3613 — Pattern at One Position

Source: https://judge.hkoi.org/task/E3613 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A text string, a pattern string and an integer p are given. Check whether the pattern occurs in the text starting exactly at position p — i.e. whether the substring of the text of length |pattern| starting at position p equals the pattern. (Positions are 1-based, as the samples establish.) On the judge page the inputs are described as fixed values stored in variables; the archived program reads them from standard input in the order shown in the samples.

## Input

Three lines: the text, the pattern, then the integer p.

## Output

Print `YES` if the pattern occurs starting exactly at position p, `NO` otherwise.

## Constraints

- The text has length at most 1000
- The pattern has length at most 100
- Lowercase English letters only
- 1 ≤ p ≤ |text| − |pattern| + 1

## Samples

### Sample 1

Input:
```
banana
ana
2
```

Output:
```
YES
```

### Sample 2

Input:
```
banana
ana
3
```

Output:
```
NO
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

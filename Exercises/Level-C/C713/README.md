# C713 — Case-insensitive string sorting

Source: https://judge.hkoi.org/task/C713 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given N strings, each consisting of lowercase and uppercase letters, sort them in alphabetical order case-insensitively.

## Input

The first line contains a single integer N. The second line contains N space-separated strings S_1, ..., S_N. It is guaranteed that the N strings are distinct when treated case-insensitively.

## Output

Output the N strings sorted in alphabetical order case-insensitively, on a single line.

## Samples

Sample 1 input:
```
6
I go to school by bus
```
Sample 1 output:
```
bus by go I school to
```

Sample 2 input:
```
5
I walk to Burger King
```
Sample 2 output:
```
Burger I King to walk
```

## Constraints

1 ≤ N ≤ 2 × 10^4; the total length of the strings is at most 3 × 10^5.

## Notes

Because the strings are guaranteed distinct case-insensitively, no tie-break rule is ever needed.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

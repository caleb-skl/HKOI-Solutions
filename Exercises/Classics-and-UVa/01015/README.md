# 01015 — Parentheses Balance

Source: https://judge.hkoi.org/task/01015 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A string is in balance if: (1) it contains none of the characters ( ) [ ] { }; or (2) it can be expressed as (X), [X] or {X} with X in balance; or (3) it can be expressed as XY with X and Y in balance. Given strings, determine whether each is in balance. (Equivalently: ignoring all non-bracket characters, the brackets must be correctly matched and nested.)

## Input

The first line is an integer N; the following N lines are the strings to be tested.

## Output

For each string, output `Yes` if it is in balance and `No` otherwise, one per line.

## Samples

Sample 1 input:
```
2
{()[()]}
([)]
```
Sample 1 output:
```
Yes
No
```

## Constraints

1 ≤ N ≤ 1000; each string has at most 1000 characters.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

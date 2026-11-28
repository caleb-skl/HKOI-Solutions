# E3813 — Operator Precedence

Source: https://judge.hkoi.org/task/E3813 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Evaluate the expression A op1 B op2 C with standard precedence: multiplication (*) binds tighter than addition (+) and subtraction (−); operators of equal precedence are evaluated left to right. There are no parentheses. (Note: the page's Input section specifies the five tokens on five separate lines, but its sample inputs are shown on a single line; the archived program reads whitespace-separated tokens, which works for both layouts.)

## Input

Five tokens: A, op1, B, op2, C (specified as five separate lines; shown space-separated in the samples).

## Output

Output the value of the evaluated expression.

## Constraints

- 0 ≤ A, B, C ≤ 100
- op1 and op2 are each one of '+', '-', '*'
- No parentheses

## Samples

### Sample 1

Input:
```
2 + 3 * 4
```

Output:
```
14
```

### Sample 2

Input:
```
10 - 4 - 2
```

Output:
```
4
```

### Sample 3

Input:
```
5 * 4 + 3
```

Output:
```
23
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

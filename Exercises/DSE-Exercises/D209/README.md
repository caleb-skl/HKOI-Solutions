# D209 — Sequence validation

Source: https://judge.hkoi.org/task/D209 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of numbers, determine whether it is valid. A sequence is valid if each number is greater than 100 and smaller than 50000, each number is distinct, and each number is greater than the previous number. (Note: the page's Sample 5 gives N = 4 followed by five numbers and expects "Invalid"; the archived program therefore also treats a mismatch between the count of numbers supplied and N as invalid. An earlier load showed a different variant outputting YES/NO with the lower bound 0 and all numbers on one line.)

## Input

Line 1: N. The following N lines each contain a number.

## Output

Output "Valid" if the sequence is valid, otherwise "Invalid".

## Constraints

- 2 ≤ N ≤ 10000

## Samples

### Sample 1

Input:
```
4
11
33
55
77
```

Output:
```
Invalid
```

### Sample 2

Input:
```
4
111
122
122
133
```

Output:
```
Invalid
```

### Sample 3

Input:
```
4
111
222
333
444
```

Output:
```
Valid
```

### Sample 4

Input:
```
4
111
222
333
50000
```

Output:
```
Invalid
```

### Sample 5

Input:
```
4
111
222
333
444
555
```

Output:
```
Invalid
```

### Sample 6

Input:
```
4
444
333
222
111
```

Output:
```
Invalid
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

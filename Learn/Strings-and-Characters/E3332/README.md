# E3332 — Chess Square Coordinates

Source: https://judge.hkoi.org/task/E3332 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

In chess notation a square is a file letter (a-h) followed by a rank digit (1-8). Convert the square into two 1-based numeric coordinates: the column number (a=1 … h=8) and the row number (the digit itself).

## Input

A single line containing the 2-character string S.

## Output

Output two integers separated by a single space: the column number, then the row number.

## Constraints

- S has length exactly 2
- First character a-h, second character 1-8

## Samples

### Sample 1

Input:
```
a1
```

Output:
```
1 1
```

### Sample 2

Input:
```
h8
```

Output:
```
8 8
```

### Sample 3

Input:
```
e4
```

Output:
```
5 4
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

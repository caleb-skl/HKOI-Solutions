# D104 — Roots of quadratic equation

Source: https://judge.hkoi.org/task/D104 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given three real numbers a, b and c (a ≠ 0), solve the equation ax² + bx + c = 0.

## Input

Three lines, each containing a real number: a, b, c.

## Output

If there are two real roots, output them to 3 decimal places, the lesser root first. If there is only one real root, output that root to 3 decimal places. If there are no real roots, output 'None'.

## Constraints

- a ≠ 0

## Samples

### Sample 1

Input:
```
1
-4
4
```

Output:
```
2.000
```

### Sample 2

Input:
```
2
6
3
```

Output:
```
-2.366 -0.634
```

### Sample 3

Input:
```
4
-12
0
```

Output:
```
0.000 3.000
```

### Sample 4

Input:
```
1
2
3
```

Output:
```
None
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

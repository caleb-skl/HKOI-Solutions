# E1718 — Arithmetic Compound Assignment

Source: https://judge.hkoi.org/task/E1718 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Write a complete program that reads an integer x. Use the compound assignment operators `+=`, `-=`, `*=`, `/=` and `%=` to update x, in that order (with operands 3, 2, 4, 3, 5 as in the supplied program), and print the value of x after each update:

```python
x = int(input())
x += 3
print(x)
x -= 2
print(x)
x *= 4
print(x)
x /= 3
print(x)
x %= 5
print(x)
```

## Input

The input consists of a single line containing one integer x.

## Output

Output five integers, one per line: the value of x after each update.

## Constraints

- -100000 ≤ x ≤ 100000

## Samples

### Sample 1

Input:
```
5
```

Output:
```
8
6
24
8
3
```

> **Note:** In Python, `/=` turns x into a float (24 / 3 = 8.0), so the bare starter would print 8.0 and 3.0; the samples show whole numbers, so the archived answer prints integral floats without the trailing .0.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

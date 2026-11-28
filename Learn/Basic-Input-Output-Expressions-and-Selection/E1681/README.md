# E1681 — Triangle Validity and Type

Source: https://judge.hkoi.org/task/E1681 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given three positive integers `A`, `B` and `C`, the lengths of the sides of a shape. Three lengths can form a triangle only if the sum of any two sides is greater than the third (A + B > C, A + C > B, B + C > A). If they form a triangle, classify it: `Equilateral` if all three sides are equal, `Isosceles` if exactly two sides are equal, `Scalene` if all three sides are different. If they cannot form a triangle, output `Not a Triangle`.

## Input

The input consists of three lines containing integers `A`, `B` and `C`.

## Output

Output exactly one of `Equilateral`, `Isosceles`, `Scalene`, or `Not a Triangle`.

## Constraints

- 1 ≤ A, B, C ≤ 99

## Samples

### Sample 1

Input:
```
3
4
5
```

Output:
```
Scalene
```

### Sample 2

Input:
```
1
2
3
```

Output:
```
Not a Triangle
```

### Sample 3

Input:
```
5
5
8
```

Output:
```
Isosceles
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

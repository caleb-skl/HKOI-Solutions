# E2831 — GCD by Remainders

Source: https://judge.hkoi.org/task/E2831 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given two positive integers A and B, compute gcd(A, B) by the Euclidean algorithm: set (r₀, r₁) = (A, B); while r₁ ≠ 0, replace the pair with (r₁, r₀ mod r₁). When the remainder becomes 0, the last non-zero remainder is the GCD.

## Input

Two lines: the first contains A, the second contains B.

## Output

Output gcd(A, B).

## Constraints

- 1 ≤ A, B ≤ 10^9

## Samples

### Sample 1

Input:
```
1071
462
```

Output:
```
21
```

### Sample 2

Input:
```
17
5
```

Output:
```
1
```

### Sample 3

Input:
```
100
80
```

Output:
```
20
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

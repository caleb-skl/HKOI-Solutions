# E2881 — LCM from a Supplied GCD

Source: https://judge.hkoi.org/task/E2881 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given two positive integers a and b together with their GCD g, compute their LCM using lcm(a, b) = (a / g) × b — dividing before multiplying to keep the intermediate result small. The result is guaranteed to fit in a signed 64-bit integer.

## Input

One line containing three integers a, b and g, separated by spaces, where g = gcd(a, b).

## Output

Output lcm(a, b).

## Constraints

- 1 ≤ a, b ≤ 10^9
- 1 ≤ g ≤ min(a, b)

## Samples

### Sample 1

Input:
```
12 18 6
```

Output:
```
36
```

### Sample 2

Input:
```
7 5 1
```

Output:
```
35
```

### Sample 3

Input:
```
100 10 10
```

Output:
```
100
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

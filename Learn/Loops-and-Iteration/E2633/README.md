# E2633 — Try the Given Prime Factors

Source: https://judge.hkoi.org/task/E2633 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a positive integer N and a list of primes, try dividing N by each prime in the list in order, repeatedly while divisible, printing each prime factor on its own line as it is divided out. If N becomes 1, stop. If the list ends and N is still greater than 1, print the remaining value of N on a separate line.

## Input

Line 1: N. Line 2: M, the number of primes. Line 3: M prime numbers separated by spaces.

## Output

Each prime factor on a separate line, in the order found; then the remaining N if it is still greater than 1.

## Constraints

- 2 ≤ N ≤ 1,000,000
- 1 ≤ M ≤ 100
- Each listed prime is between 2 and 1,000,000, in ascending order

## Samples

### Sample 1

Input:
```
60
2
2 3
```

Output:
```
2
2
3
5
```

### Sample 2

Input:
```
12
2
2 3
```

Output:
```
2
2
3
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

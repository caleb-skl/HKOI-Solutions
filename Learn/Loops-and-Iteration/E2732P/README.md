# E2732P — First Digit-Sum Match or None (Python)

Source: https://judge.hkoi.org/task/E2732P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied program: for each value from A through B, if its digit sum equals K, print the value and break; if no value matches, the for–else clause prints `None`.

## Input

One line with three integers A, B and K.

## Output

Output the first integer in [A, B] whose digit sum is K, or `None` if there is none.

## Constraints

- 1 ≤ A ≤ B ≤ 10000
- 1 ≤ K ≤ 36

## Samples

### Sample 1

Input:
```
10 20 5
```

Output:
```
14
```

### Sample 2

Input:
```
90 95 30
```

Output:
```
None
```

> **Note:** The judge page's wording is muddled: it asks for the `if` that prints and breaks, but that `if` is already present in the starter, and the TODO region sits where the for–else belongs. The archived program is the completed, working version.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

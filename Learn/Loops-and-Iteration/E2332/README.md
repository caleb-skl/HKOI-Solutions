# E2332 — Largest Two of Three Values

Source: https://judge.hkoi.org/task/E2332 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given three integers, output the largest and second-largest values among them, each on its own line.

## Input

The input contains three integers on one line, separated by single spaces.

## Output

Output the largest value on the first line and the second-largest value on the second line.

## Constraints

- Each value is between -10^9 and 10^9 inclusive

## Samples

### Sample 1

Input:
```
8 5 3
```

Output:
```
8
5
```

### Sample 2

Input:
```
-4 -9 -1
```

Output:
```
-4
-9
```

> **Note:** Sample 2 on the judge page appears wrong: for input -4 -9 -1 the largest value is -1 and the second-largest is -4, but the page shows -4 and -9. The archived solution follows the stated rule (sort descending, print the top two), which gives -1 and -4 for that input.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

# E2533 — Row Number Grid

Source: https://judge.hkoi.org/task/E2533 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Print a grid with H rows and W columns. Each cell contains the number of its row (1-based), repeated W times with no spaces or separators.

## Input

One line with two integers H and W, separated by one space.

## Output

H lines; line r contains W copies of the digit r.

## Constraints

- 1 ≤ H ≤ 9
- 1 ≤ W ≤ 9

## Samples

### Sample 1

Input:
```
3 5
```

Output:
```
11111
22222
33333
```

### Sample 2

Input:
```
3
```

Output:
```
111
222
333
```

> **Note:** Sample 2 on the judge page shows only a single input value (3) with a 3×3 output; the archived solution treats a lone value as H = W, and otherwise follows the stated two-integer input.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

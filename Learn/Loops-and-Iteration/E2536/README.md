# E2536 — Checkerboard

Source: https://judge.hkoi.org/task/E2536 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Print a checkerboard with H rows and W columns. The cell at row r and column c (0-based) is `#` if r + c is even and `.` if r + c is odd, with no spaces or separators.

## Input

One line with two integers H and W, separated by one space.

## Output

H lines, each with W characters, `#` or `.`.

## Constraints

- 1 ≤ H ≤ 100
- 1 ≤ W ≤ 100

## Samples

### Sample 1

Input:
```
3 4
```

Output:
```
#.#.
.#.#
#.#.
```

### Sample 2

Input:
```
1 1
```

Output:
```
#
```

### Sample 3

Input:
```
2 2
```

Output:
```
#.
.#
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

# E2131 — Count from A to B in Steps of K

Source: https://judge.hkoi.org/task/E2131 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read three integers A, B and K. Consider the sequence A, A + K, A + 2K, ... Output each term that is less than or equal to B, each on a separate line.

## Input

The input contains three integers A, B and K, separated by spaces.

## Output

Each term of the sequence up to B, one per line; empty output if the sequence is empty.

## Constraints

- 0 ≤ A, B ≤ 100
- 1 ≤ K ≤ 100

## Samples

### Sample 1

Input:
```
2 10 3
```

Output:
```
2
5
8
```

### Sample 2

Input:
```
5 5 2
```

Output:
```
5
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

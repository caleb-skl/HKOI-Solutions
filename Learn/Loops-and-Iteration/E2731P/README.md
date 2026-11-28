# E2731P — Completion Marker (Python)

Source: https://judge.hkoi.org/task/E2731P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Trace task: the supplied program reads a limit, then loops value = 1..6, printing each value and breaking if value × value exceeds the limit; the loop's `else` prints `Complete` only if the loop never breaks, and `Done` is printed at the end regardless. The archived file is the program itself, which produces the required output for any test input.

## Input

The input consists of a single integer (the limit).

## Output

The exact output of the supplied program for the given input.

## Constraints

- 1 ≤ limit ≤ 100

## Samples

### Sample 1

Input:
```
20
```

Output:
```
1
2
3
4
5
Done
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

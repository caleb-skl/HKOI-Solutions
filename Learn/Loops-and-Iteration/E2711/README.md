# E2711 — Skip and Stop

Source: https://judge.hkoi.org/task/E2711 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Trace task: the supplied program reads an upper bound and a stop value, then loops from 1 to the upper bound — breaking at the stop value, skipping even numbers with `continue`, printing the other numbers, and finally printing `Done`. The archived file is the program itself, which produces the required output for any test input.

## Input

Two integers, each on a separate line: the upper bound, then the stop value.

## Output

The exact output of the supplied program for the given input.

## Constraints

- 1 ≤ upper_bound ≤ 100
- 1 ≤ stop_value ≤ upper_bound

## Samples

### Sample 1

Input:
```
9
7
```

Output:
```
1
3
5
Done
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

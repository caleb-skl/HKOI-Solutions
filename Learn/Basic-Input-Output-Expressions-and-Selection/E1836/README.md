# E1836 — Floating-Point Equality

Source: https://judge.hkoi.org/task/E1836 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Output-only task. Trace the read-only program below, which performs four equality checks on floating-point numbers, and submit exactly four lines — the output of each comparison in order (Equal or Not equal):

```python
a = 0.1 + 0.2
b = 0.3
# check 1: a == b
c = 0.25 + 0.5
d = 0.75
# check 2: c == d
e = 0.8125 * 3
f = 2.4375
# check 3: e == f
g = 1 + 0.00000000000000001
h = 1
# check 4: g == h
```

## Input

There is no input for this task.

## Output

Submit exactly four lines: the result (Equal or Not equal) of each of the four comparisons, in order.

## Constraints

- Output-only task — no input

## Samples

> **Note:** Worked out from IEEE 754 double arithmetic: 0.1 + 0.2 ≠ 0.3 (Not equal); 0.25 + 0.5 = 0.75 exactly (Equal); 0.8125 × 3 = 2.4375 exactly (Equal); 1 + 1e-17 rounds back to 1 (Equal). The judge page's own Tutorial contradicts itself about checks 3 and 4; the values here are what the program actually prints.

## Answer

See [`output.txt`](./output.txt) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

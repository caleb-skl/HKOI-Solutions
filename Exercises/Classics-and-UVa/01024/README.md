# 01024 — HPA Addition

Source: https://judge.hkoi.org/task/01024 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Calculate the sum of two numbers, each of which may be up to 10000 digits long (HPA = high-precision arithmetic).

## Input

The input consists of 2 lines, each containing not more than 10000 digits representing a number.

## Output

One line containing the sum.

## Samples

Sample 1 input:
```
1234567890
1357924680
```
Sample 1 output:
```
2592492570
```

## Constraints

Each number has at most 10000 digits.

## Notes

The addition is done digit by digit, so the 10000-digit operands (and a possible 10001-digit sum) are handled exactly; Python's built-in integers would also work but have a default conversion limit of 4300 digits.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

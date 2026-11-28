# 01025 — Recurring Decimals

Source: https://judge.hkoi.org/task/01025 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Express the fraction n/d in decimal form. If d divides n, print just the integral quotient. If the decimal terminates, print it in plain decimal form. If it recurs, print the non-recurring digits after the decimal point followed by the recurring part enclosed in square brackets, e.g. 1/6 = `0.1[6]` and 160/99 = `1.[61]`.

## Input

The input consists of two positive integers separated by a space: the numerator n (1 ≤ n ≤ 2147483647) and the denominator d (1 ≤ d ≤ 9999).

## Output

The decimal representation of n/d in the format described above.

## Samples

Sample 1 input:
```
30 15
```
Sample 1 output:
```
2
```

Sample 2 input:
```
20 8
```
Sample 2 output:
```
2.5
```

Sample 3 input:
```
1 6
```
Sample 3 output:
```
0.1[6]
```

Sample 4 input:
```
160 99
```
Sample 4 output:
```
1.[61]
```

## Constraints

1 ≤ n ≤ 2147483647; 1 ≤ d ≤ 9999.

## Notes

Long division with a remainder-to-position map gives the shortest recurring block automatically: the cycle begins where the repeated remainder first occurred. A terminating decimal is printed without brackets and without trailing zeros (the division stops the moment the remainder reaches 0).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

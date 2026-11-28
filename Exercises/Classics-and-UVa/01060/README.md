# 01060 — Depreciation

Source: https://judge.hkoi.org/task/01060 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A machine with an initial value of P dollars depreciates by R percent per week. That is, at the end of every week, the value of the machine decreases by R% of its value at the start of the week. For example, if a machine is worth 100 dollars and the rate of depreciation is 5%, the value of the machine will be 95 dollars after one week.

However, in accounting, the depreciation is usually truncated to the nearest cent. That is, if a machine is worth 100.01 dollars, the depreciation amount is 100.01 × 0.05 = 5.0005 dollars and the depreciation is 5 dollars (ignoring the amount less than a cent), so the value of the machine is 100.01 − 5 = 95.01 dollars after one week.

We are interested in finding the value of a machine after n weeks.

## Input

The input consists of 3 values P, R and n. P is the initial value of the machine, R is the percentage of depreciation per week, and n is the number of weeks.

## Output

Print the value of the machine after n weeks correct to 2 decimal places.

## Samples

Sample 1 input:
```
5000.00 2 4
```
Sample 1 output:
```
4611.85
```

Sample 2 input:
```
44281.15 10 10
```
Sample 2 output:
```
15439.91
```

## Constraints

No bounds for P, R or n are given on the judge page.

## Notes

The weekly depreciation is truncated (not rounded) to whole cents before being deducted, which is why Sample 2 (15439.91) is slightly higher than the untruncated value of about 15439.88. The archived program uses decimal arithmetic, truncates each week's depreciation down to the cent, and stops early once the weekly depreciation truncates to zero.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

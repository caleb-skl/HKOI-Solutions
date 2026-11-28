# 01026 — HPA Multiplication

Source: https://judge.hkoi.org/task/01026 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Calculate the product of two integers, each of which may be up to 5000 digits long (HPA = high-precision arithmetic). Either number may be negative; a negative number is written with a leading `-`, and non-negative numbers carry no sign.

## Input

The input consists of 2 lines, each containing one integer with no more than 5000 digits. There is no sign character for non-negative numbers.

## Output

One line containing the product. Do not output a sign for non-negative numbers.

## Samples

Sample 1 input:
```
1234567890
-1357924680
```
Sample 1 output:
```
-1676450206966525200
```

## Constraints

Each integer has at most 5000 digits.

## Notes

The Input sentence says each line contains "two integers"; the sample shows one integer per line (two in total, as the description says), and the archived program follows the sample. Python's arbitrary-precision integers handle 5000-digit operands directly once the default 4300-digit string-conversion limit is raised.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

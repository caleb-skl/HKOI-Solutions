# E4833P — List Comprehension Transformation (Python)

Source: https://judge.hkoi.org/task/E4833P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given N integers, print the square of each integer, one per line. A list comprehension transforms the list: [value * value for value in values]. (The program shown on the page hard-codes the sample values; the archived program reads the input as specified.)

## Input

Line 1: N. Line 2: N integers.

## Output

Output N lines: the square of the value at index i on line i+1.

## Constraints

- 1 ≤ N ≤ 100
- -1,000 ≤ values[i] ≤ 1,000

## Samples

### Sample 1

Input:
```
5
-3 0 4 -2 10
```

Output:
```
9
0
16
4
100
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

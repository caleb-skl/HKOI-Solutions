# C712 — Radix sort

Source: https://judge.hkoi.org/task/C712 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Perform radix sort (LSD, base 10, stable counting sort per digit) on 4-digit integers: sort by the units digit, then the tens digit, then the hundreds digit, then the thousands digit, outputting the array after each step.

## Input

The first line contains a single integer N. The second line contains N integers a_i.

## Output

Output 4 lines, each containing N integers: the array after sorting by the units digit, tens digit, hundreds digit and thousands digit respectively.

## Samples

Sample 1 input:
```
4
9654 3436 1879 9177
```
Sample 1 output:
```
9654 3436 9177 1879
3436 9654 9177 1879
9177 3436 9654 1879
1879 3436 9177 9654
```

## Constraints

1 ≤ N ≤ 100; 1 ≤ a_i ≤ 9999.

## Notes

Each pass must be stable for LSD radix sort to work; Python's sorted() is stable, so keying each pass on the current digit is enough. Numbers are treated as 4-digit with leading zeros (a_i ≥ 1, and the thousands pass puts e.g. 500 before 1000).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

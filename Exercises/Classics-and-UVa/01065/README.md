# 01065 — Subtraction

Source: https://judge.hkoi.org/task/01065 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given two positive integers A and B, each has no more than 70 digits. The input contains two lines. The first line is the number A and the second line is the number B. Write a program to find C such that C = A − B. Output format must be the same as those of the sample outputs. Note that the last line of the output is preceded by a minus sign if and only if C is negative.

## Input

Two lines: the number A, then the number B. Each has no more than 70 digits.

## Output

A four-line vertical subtraction layout matching the samples (see Notes).

## Samples

Sample 1 input:
```
23456789876543210
1234567898765
```
Sample 1 output:
```
 23456789876543210
-    1234567898765
------------------
 23455555308644445
```

Sample 2 input:
```
999998888877777666665555544444333332222211111
999998888877777666665555544444333332222211110
```
Sample 2 output:
```
 999998888877777666665555544444333332222211111
-999998888877777666665555544444333332222211110
----------------------------------------------
                                             1
```

Sample 3 input:
```
99987
99999
```
Sample 3 output:
```
 99987
-99999
------
-   12
```

## Constraints

A and B each have no more than 70 digits.

## Notes

The statement never spells out the layout rule; the rule that fits all three samples is: let W = max(number of digits of A, number of digits of B) + 1. Line 1 is A right-aligned in width W. Line 2 is '−' followed by B right-aligned in width W − 1. Line 3 is W minus signs. Line 4 is |C| right-aligned in width W − 1, preceded by '−' if C is negative and by a space otherwise.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

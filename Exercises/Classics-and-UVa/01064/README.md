# 01064 — Mode of Examination Scores

Source: https://judge.hkoi.org/task/01064 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

The input contains the examination score of N students (1 ≤ N ≤ 100000). Each score occupies one line (right justified in a column of 6 characters wide) and the score may be any number between 0 and 100 inclusive, correct to two decimal places. In addition, the first line of the input contains an integer showing the number of students N. Write a program to find the mode of these scores, i.e. the score which most number of students obtained. If there is more than one mode, arrange them in ascending order and display them all, one per line and also right justified in a column of 6 characters wide.

## Input

The first line contains the integer N. Each of the next N lines contains one score between 0 and 100 inclusive, correct to two decimal places, right justified in a column of 6 characters wide.

## Output

Every mode of the scores, in ascending order, one per line, each right justified in a column of 6 characters wide.

## Samples

Sample 1 input:
```
10
45.30
78.42
50.00
36.90
100.00
78.42
62.10
49.99
50.00
8.76
```
Sample 1 output (each line right justified in a 6-character column):
```
 50.00
 78.42
```

## Constraints

1 ≤ N ≤ 100000; each score is between 0 and 100 inclusive, correct to two decimal places.

## Notes

The judge page has no separate Input/Output sections; the format above is taken from its single narrative paragraph. In the sample, 50.00 and 78.42 each occur twice and every other score once.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

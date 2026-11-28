# E2312 — Count Values in a Range

Source: https://judge.hkoi.org/task/E2312 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a range [L, R] and a series of integers, count how many of the integers fall within the range, inclusive of both ends.

## Input

The first line contains an integer N. The second line contains two integers L and R. The next N lines each contain one integer.

## Output

Output the count of integers within [L, R].

## Constraints

- 0 ≤ N ≤ 100
- -10^9 ≤ L ≤ R ≤ 10^9
- Each value is between -10^9 and 10^9 inclusive

## Samples

### Sample 1

Input:
```
5
10 20
5
10
15
20
25
```

Output:
```
3
```

### Sample 2

Input:
```
4
-5 5
-10
-6
6
12
```

Output:
```
0
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).

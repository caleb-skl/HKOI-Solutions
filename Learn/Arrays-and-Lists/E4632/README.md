# E4632 — Update Then Find the Maximum

Source: https://judge.hkoi.org/task/E4632 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a list of N integers (0-based indices), update the value at index i to new_value, then print the maximum value in the updated array, followed by all values of the updated array on a single line.

## Input

Line 1: N. Line 2: N integers. Line 3: i, the 0-based index to update. Line 4: new_value.

## Output

Line 1: the maximum value in the updated array. Line 2: all N values of the updated array, separated by a single space.

## Constraints

- 1 ≤ N ≤ 100
- 0 ≤ i < N
- -1,000 ≤ each value and new_value ≤ 1,000

## Samples

### Sample 1

Input:
```
5
10 20 30 40 50
2
99
```

Output:
```
99
10 20 99 40 50
```

### Sample 2

Input:
```
3
5 5 5
0
-10
```

Output:
```
5
-10 5 5
```

### Sample 3

Input:
```
4
-5 -2 -8 -1
3
-20
```

Output:
```
-2
-5 -2 -8 -20
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
